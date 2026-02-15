mod transpiler;

use clap::{Args, Parser, Subcommand};
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use transpiler::{default_output_path, Transpiler};

#[derive(Parser, Debug)]
#[command(name = "gdbasic")]
#[command(about = "BASIC transpiler and toolchain runner", long_about = None)]
struct Cli {
    #[command(subcommand)]
    command: Commands,
}

#[derive(Subcommand, Debug)]
enum Commands {
    Transpile(TranspileArgs),
    Compile(CompileArgs),
    Run(RunArgs),
    Debug(DebugArgs),
}

#[derive(Args, Debug)]
struct TranspileArgs {
    input: PathBuf,
    #[arg(short, long)]
    output: Option<PathBuf>,
    #[arg(long, default_value_t = false)]
    debug: bool,
    #[arg(long, default_value_t = false)]
    emit_comments: bool,
}

#[derive(Args, Debug)]
struct CompileArgs {
    input: PathBuf,
    #[arg(short, long)]
    output: Option<PathBuf>,
    #[arg(long)]
    cpp_out: Option<PathBuf>,
    #[arg(long, default_value = "g++")]
    cxx: String,
    #[arg(long, default_value_t = false)]
    emit_comments: bool,
}

#[derive(Args, Debug)]
struct RunArgs {
    input: PathBuf,
    #[arg(long, default_value = "g++")]
    cxx: String,
    #[arg(long, default_value_t = false)]
    emit_comments: bool,
}

#[derive(Args, Debug)]
struct DebugArgs {
    input: PathBuf,
    #[arg(long, default_value = "g++")]
    cxx: String,
    #[arg(long, default_value_t = false)]
    emit_comments: bool,
}

fn transpile_file(input: &Path, output: Option<PathBuf>, emit_comments: bool) -> Result<PathBuf, String> {
    let source = fs::read_to_string(input).map_err(|e| format!("failed to read {}: {e}", input.display()))?;
    let mut transpiler = Transpiler::new(emit_comments);
    let generated = transpiler.transpile(&source);

    let out_path = output.unwrap_or_else(|| default_output_path(input));
    fs::write(&out_path, generated)
        .map_err(|e| format!("failed to write {}: {e}", out_path.display()))?;
    Ok(out_path)
}

fn compile_cpp(cxx: &str, cpp: &Path, output_bin: &Path, debug_symbols: bool) -> Result<(), String> {
    let mut cmd = Command::new(cxx);
    cmd.arg("-std=c++17");
    if debug_symbols {
        cmd.arg("-g");
    }
    cmd.arg("-I.")
        .arg(cpp)
        .arg("-o")
        .arg(output_bin)
        .stdin(Stdio::inherit())
        .stdout(Stdio::inherit())
        .stderr(Stdio::inherit());

    let status = cmd.status().map_err(|e| format!("failed to run {cxx}: {e}"))?;
    if !status.success() {
        return Err(format!("{cxx} failed with status {status}"));
    }
    Ok(())
}

fn temp_bin_for_input(input: &Path) -> PathBuf {
    let stem = input.file_stem().and_then(|s| s.to_str()).unwrap_or("program");
    PathBuf::from(format!("/tmp/{}_gdbasic", stem))
}

fn main() -> Result<(), String> {
    let cli = Cli::parse();

    match cli.command {
        Commands::Transpile(args) => {
            let out = transpile_file(&args.input, args.output, args.emit_comments)?;
            println!("{}", out.display());
        }
        Commands::Compile(args) => {
            let cpp_out = args.cpp_out.or_else(|| Some(default_output_path(&args.input)));
            let cpp = transpile_file(&args.input, cpp_out, args.emit_comments)?;
            let bin = args
                .output
                .unwrap_or_else(|| temp_bin_for_input(&args.input));
            compile_cpp(&args.cxx, &cpp, &bin, false)?;
            println!("{}", bin.display());
        }
        Commands::Run(args) => {
            let cpp = transpile_file(&args.input, None, args.emit_comments)?;
            let bin = temp_bin_for_input(&args.input);
            compile_cpp(&args.cxx, &cpp, &bin, false)?;

            let status = Command::new(&bin)
                .stdin(Stdio::inherit())
                .stdout(Stdio::inherit())
                .stderr(Stdio::inherit())
                .status()
                .map_err(|e| format!("failed to run {}: {e}", bin.display()))?;

            if !status.success() {
                return Err(format!("program exited with status {status}"));
            }
        }
        Commands::Debug(args) => {
            let cpp = transpile_file(&args.input, None, args.emit_comments)?;
            let bin = temp_bin_for_input(&args.input);
            compile_cpp(&args.cxx, &cpp, &bin, true)?;

            let status = Command::new("gdb")
                .arg(&bin)
                .stdin(Stdio::inherit())
                .stdout(Stdio::inherit())
                .stderr(Stdio::inherit())
                .status()
                .map_err(|e| format!("failed to run gdb: {e}"))?;

            if !status.success() {
                return Err(format!("gdb exited with status {status}"));
            }
        }
    }

    Ok(())
}
