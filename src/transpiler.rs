use regex::Regex;
use std::collections::BTreeSet;

#[derive(Clone, Debug)]
struct BasicStatement {
    line: i32,
    statement: String,
    original_line: String,
}

fn is_keyword(token: &str) -> bool {
    matches!(
        token,
        "ABS"
            | "AND"
            | "ASC"
            | "ATN"
            | "CHR"
            | "COS"
            | "DATA"
            | "DIM"
            | "ELSE"
            | "END"
            | "ENDIF"
            | "ERR"
            | "ERL"
            | "EXP"
            | "FOR"
            | "GOSUB"
            | "GOTO"
            | "IF"
            | "INPUT"
            | "INT"
            | "LEFT"
            | "LEN"
            | "LET"
            | "LCASE"
            | "LOG"
            | "MID"
            | "NEXT"
            | "NOT"
            | "ON"
            | "OR"
            | "PRINT"
            | "READ"
            | "REM"
            | "RESUME"
            | "RESTORE"
            | "RETURN"
            | "RIGHT"
            | "RND"
            | "SGN"
            | "SIN"
            | "SPC"
            | "SQR"
            | "STEP"
            | "STOP"
            | "STRS"
            | "TAB"
            | "TAN"
            | "THEN"
            | "TO"
            | "TROFF"
            | "TRON"
            | "UCASE"
            | "VAL"
    )
}

fn split_outside_quotes(text: &str, delimiter: char) -> Vec<String> {
    let mut chunks: Vec<String> = Vec::new();
    let mut current = String::new();
    let mut in_string = false;

    for ch in text.chars() {
        if ch == '"' {
            in_string = !in_string;
            current.push(ch);
        } else if ch == delimiter && !in_string {
            chunks.push(current.trim().to_string());
            current.clear();
        } else {
            current.push(ch);
        }
    }

    chunks.push(current.trim().to_string());
    chunks
}

fn map_var(name: &str) -> String {
    if let Some(stripped) = name.strip_suffix('$') {
        format!("s_{stripped}")
    } else {
        name.to_string()
    }
}

fn replace_outside_quotes<F>(text: &str, replacer: F) -> String
where
    F: Fn(&str) -> String,
{
    let mut parts: Vec<String> = Vec::new();
    let mut in_string = false;
    let mut current = String::new();

    for ch in text.chars() {
        if ch == '"' {
            if !in_string {
                parts.push(replacer(&current));
                current.clear();
                current.push(ch);
                in_string = true;
            } else {
                current.push(ch);
                parts.push(current.clone());
                current.clear();
                in_string = false;
            }
        } else {
            current.push(ch);
        }
    }

    if !current.is_empty() {
        if in_string {
            parts.push(current);
        } else {
            parts.push(replacer(&current));
        }
    }

    parts.concat()
}

fn rewrite_vars(text: &str) -> String {
    let ident_re = Regex::new(r"[A-Za-z][A-Za-z0-9]*\$?").expect("valid regex");
    replace_outside_quotes(text, |segment| {
        ident_re
            .replace_all(segment, |caps: &regex::Captures| {
                let tok = caps.get(0).map_or("", |m| m.as_str());
                let upper = tok.to_uppercase();
                if is_keyword(&upper) {
                    tok.to_string()
                } else if tok.ends_with('$') {
                    map_var(tok)
                } else {
                    tok.to_string()
                }
            })
            .to_string()
    })
}

fn rewrite_array_access(text: &str) -> String {
    replace_outside_quotes(text, |segment| {
        let chars: Vec<char> = segment.chars().collect();
        let mut out = String::new();
        let mut i = 0usize;

        while i < chars.len() {
            let ch = chars[i];
            if ch.is_ascii_alphabetic() || ch == '_' {
                let start = i;
                i += 1;
                while i < chars.len() && (chars[i].is_ascii_alphanumeric() || chars[i] == '_') {
                    i += 1;
                }
                let tok: String = chars[start..i].iter().collect();
                let mut j = i;
                while j < chars.len() && chars[j].is_whitespace() {
                    j += 1;
                }

                if j < chars.len() && chars[j] == '(' && !is_keyword(&tok.to_uppercase()) {
                    let mut depth = 0i32;
                    let mut k = j;
                    let mut found = false;
                    while k < chars.len() {
                        if chars[k] == '(' {
                            depth += 1;
                        } else if chars[k] == ')' {
                            depth -= 1;
                            if depth == 0 {
                                let inner: String = chars[j + 1..k].iter().collect();
                                out.push_str(&tok);
                                out.push('[');
                                out.push_str(&inner);
                                out.push(']');
                                i = k + 1;
                                found = true;
                                break;
                            }
                        }
                        k += 1;
                    }

                    if found {
                        continue;
                    }
                }

                out.push_str(&tok);
                continue;
            }

            out.push(ch);
            i += 1;
        }

        out
    })
}

fn find_top_level_slash(s: &str) -> Option<usize> {
    let chars: Vec<char> = s.chars().collect();
    let mut depth = 0i32;
    let mut in_string = false;

    for (idx, ch) in chars.iter().enumerate() {
        if *ch == '"' {
            in_string = !in_string;
        } else if in_string {
            continue;
        } else if *ch == '(' {
            depth += 1;
        } else if *ch == ')' {
            depth -= 1;
        } else if *ch == '/' && depth == 0 {
            return Some(idx);
        }
    }

    None
}

fn rewrite_division(expr: &str) -> String {
    let trimmed = expr.trim();
    if let Some(idx) = find_top_level_slash(trimmed) {
        let chars: Vec<char> = trimmed.chars().collect();
        let left: String = chars[..idx].iter().collect();
        let right: String = chars[idx + 1..].iter().collect();
        let left_rewritten = rewrite_division(&left);
        let right_rewritten = rewrite_division(&right);
        format!("safe_div({}, {})", left_rewritten.trim(), right_rewritten.trim())
    } else {
        trimmed.to_string()
    }
}

fn rewrite_expr(expr: &str) -> String {
    let mut out = rewrite_vars(expr);
    out = rewrite_array_access(&out);
    out = replace_outside_quotes(&out, |s| s.replace("<>", "!="));
    out = replace_outside_quotes(&out, rewrite_division);
    out.trim().to_string()
}

fn parse_data_items(payload: &str) -> Vec<(String, String)> {
    let items = split_outside_quotes(payload, ',');
    let mut out: Vec<(String, String)> = Vec::new();

    for item in items {
        if item.is_empty() {
            continue;
        }
        let value = item.trim().to_string();
        if value.len() >= 2 && value.starts_with('"') && value.ends_with('"') {
            out.push(("str".to_string(), value));
        } else {
            out.push(("num".to_string(), rewrite_expr(&value)));
        }
    }

    out
}

fn collect_vars(
    statements: &[BasicStatement],
) -> (BTreeSet<String>, BTreeSet<String>, BTreeSet<String>, BTreeSet<String>) {
    let mut numeric_vars: BTreeSet<String> = BTreeSet::new();
    let mut string_vars: BTreeSet<String> = BTreeSet::new();
    let mut numeric_arrays: BTreeSet<String> = BTreeSet::new();
    let mut string_arrays: BTreeSet<String> = BTreeSet::new();

    let dim_re = Regex::new(r"(?i)^DIM\s+(.+)$").expect("valid regex");
    let dim_entry_re = Regex::new(r"^\s*([A-Za-z][A-Za-z0-9]*\$?)\s*\((.+)\)\s*$").expect("valid regex");
    let input_read_re = Regex::new(r"(?i)^(INPUT|READ)\s+(.+)$").expect("valid regex");
    let ident_start_re = Regex::new(r"^([A-Za-z][A-Za-z0-9]*\$?)").expect("valid regex");
    let assign_re = Regex::new(r"(?i)(?:^|\s)(?:LET\s+)?([A-Za-z][A-Za-z0-9]*\$?)\s*=").expect("valid regex");
    let for_re = Regex::new(r"(?i)\bFOR\s+([A-Za-z][A-Za-z0-9]*\$?)\s*=").expect("valid regex");

    for stmt in statements {
        let text = stmt.statement.trim();

        if let Some(caps) = dim_re.captures(text) {
            let entries = split_outside_quotes(caps.get(1).map_or("", |m| m.as_str()), ',');
            for entry in entries {
                if let Some(m) = dim_entry_re.captures(&entry) {
                    let name = m.get(1).map_or("", |mm| mm.as_str());
                    let mapped = map_var(name);
                    if name.ends_with('$') {
                        string_arrays.insert(mapped);
                    } else {
                        numeric_arrays.insert(mapped);
                    }
                }
            }
            continue;
        }

        if let Some(caps) = input_read_re.captures(text) {
            let names = split_outside_quotes(caps.get(2).map_or("", |m| m.as_str()), ',');
            for name in names {
                let cleaned = name.trim();
                if cleaned.is_empty() {
                    continue;
                }
                if let Some(m) = ident_start_re.captures(cleaned) {
                    let ident = m.get(1).map_or("", |mm| mm.as_str());
                    let mapped = map_var(ident);
                    if ident.ends_with('$') {
                        string_vars.insert(mapped);
                    } else {
                        numeric_vars.insert(mapped);
                    }
                }
            }
        }

        for caps in assign_re.captures_iter(text) {
            let ident = caps.get(1).map_or("", |m| m.as_str());
            let mapped = map_var(ident);
            if ident.ends_with('$') {
                string_vars.insert(mapped);
            } else {
                numeric_vars.insert(mapped);
            }
        }

        for caps in for_re.captures_iter(text) {
            let ident = caps.get(1).map_or("", |m| m.as_str());
            let mapped = map_var(ident);
            if ident.ends_with('$') {
                string_vars.insert(mapped);
            } else {
                numeric_vars.insert(mapped);
            }
        }
    }

    for n in &numeric_arrays {
        numeric_vars.remove(n);
    }
    for s in &string_arrays {
        string_vars.remove(s);
    }

    (numeric_vars, string_vars, numeric_arrays, string_arrays)
}

pub struct Transpiler {
    emit_comments: bool,
    gosub_counter: i32,
    gosub_ids: Vec<i32>,
    data_items: Vec<(String, String)>,
}

impl Transpiler {
    pub fn new(emit_comments: bool) -> Self {
        Self {
            emit_comments,
            gosub_counter: 0,
            gosub_ids: Vec::new(),
            data_items: Vec::new(),
        }
    }

    fn rewrite_print(&self, payload: &str) -> String {
        if payload.trim().is_empty() {
            return "PRINT NL".to_string();
        }

        let mut items: Vec<String> = Vec::new();
        let mut seps: Vec<char> = Vec::new();
        let mut current = String::new();
        let mut in_string = false;

        for ch in payload.chars() {
            if ch == '"' {
                in_string = !in_string;
                current.push(ch);
            } else if (ch == ';' || ch == ',') && !in_string {
                items.push(current.trim().to_string());
                current.clear();
                seps.push(ch);
            } else {
                current.push(ch);
            }
        }
        items.push(current.trim().to_string());

        let mut out_parts: Vec<String> = vec!["PRINT".to_string()];
        for (idx, item) in items.iter().enumerate() {
            if !item.is_empty() {
                out_parts.push(rewrite_expr(item));
            }
            if idx < seps.len() {
                out_parts.push(if seps[idx] == ';' {
                    "SEMI".to_string()
                } else {
                    "COMMA".to_string()
                });
            }
        }

        out_parts.push("SEMI".to_string());
        out_parts.push("NL".to_string());
        out_parts.join(" ")
    }

    fn rewrite_on_dispatch(&self, expr: &str, payload: &str) -> String {
        let targets: Vec<String> = payload
            .split(',')
            .map(|x| x.trim().to_string())
            .filter(|x| !x.is_empty())
            .collect();

        let mut clauses: Vec<String> = Vec::new();
        for (i, target) in targets.iter().enumerate() {
            clauses.push(format!("case {}: GOTO({}); break;", i + 1, target));
        }

        format!("switch ((int){}) {{ {} }}", rewrite_expr(expr), clauses.join(" "))
    }

    fn rewrite_statement(&mut self, statement: &str) -> (Vec<String>, Option<String>) {
        let text = statement.trim();
        if text.is_empty() {
            return (vec![";".to_string()], None);
        }

        let rem_re = Regex::new(r"(?i)^REM\b").expect("valid regex");
        if rem_re.is_match(text) {
            let payload = Regex::new(r"(?i)^REM\s*")
                .expect("valid regex")
                .replace(text, "")
                .to_string();
            return (vec![format!("REM({payload});")], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^DATA\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            self.data_items
                .extend(parse_data_items(caps.get(1).map_or("", |m| m.as_str())));
            return (vec![";".to_string()], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^PRINT\s*(.*)$")
            .expect("valid regex")
            .captures(text)
        {
            return (
                vec![format!("{};", self.rewrite_print(caps.get(1).map_or("", |m| m.as_str())))],
                None,
            );
        }

        if let Some(caps) = Regex::new(r"(?i)^ON\s+ERROR\s+GOTO\s+(\d+)\s*$")
            .expect("valid regex")
            .captures(text)
        {
            let target = caps.get(1).map_or("0", |m| m.as_str()).parse::<i32>().unwrap_or(0);
            if target == 0 {
                return (vec!["ON_ERROR_OFF;".to_string()], None);
            }
            return (vec![format!("ON_ERROR_GOTO({target});")], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^ON\s+(.+?)\s+GOTO\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            return (
                vec![format!(
                    "{};",
                    self.rewrite_on_dispatch(
                        caps.get(1).map_or("", |m| m.as_str()),
                        caps.get(2).map_or("", |m| m.as_str())
                    )
                )],
                None,
            );
        }

        if let Some(caps) = Regex::new(r"(?i)^ON\s+(.+?)\s+GOSUB\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            let expr = caps.get(1).map_or("", |m| m.as_str());
            let targets: Vec<String> = caps
                .get(2)
                .map_or("", |m| m.as_str())
                .split(',')
                .map(|x| x.trim().to_string())
                .filter(|x| !x.is_empty())
                .collect();

            let mut clauses: Vec<String> = Vec::new();
            let mut labels: Vec<String> = Vec::new();

            for (i, target) in targets.iter().enumerate() {
                self.gosub_counter += 1;
                let gid = self.gosub_counter;
                self.gosub_ids.push(gid);
                clauses.push(format!(
                    "case {}: _gosub_stack.push((_ReturnAddr){}); GOTO({});",
                    i + 1,
                    gid,
                    target
                ));
                labels.push(format!("_R{gid}: ;"));
            }

            let mut lines = vec![format!(
                "switch ((int){}) {{ {} default: break; }};",
                rewrite_expr(expr),
                clauses.join(" ")
            )];
            lines.extend(labels);
            return (lines, None);
        }

        if let Some(caps) = Regex::new(r"(?i)^IF\s+(.+?)\s+THEN\s*(.*)$")
            .expect("valid regex")
            .captures(text)
        {
            let cond = rewrite_expr(caps.get(1).map_or("", |m| m.as_str()));
            let tail = caps.get(2).map_or("", |m| m.as_str()).trim().to_string();
            if !tail.is_empty() {
                let (inner, inner_ret) = self.rewrite_statement(&tail);
                let merged = inner
                    .iter()
                    .map(|part| format!("{};", part.trim_end_matches(';')))
                    .collect::<Vec<_>>()
                    .join(" ");
                return (vec![format!("IF({cond}) THEN {merged} ENDIF")], inner_ret);
            }
            return (vec![format!("IF({cond}) THEN ENDIF")], None);
        }

        if let Some(caps) = Regex::new(
            r"(?i)^FOR\s+([A-Za-z][A-Za-z0-9]*\$?)\s*=\s*(.+?)\s+TO\s+(.+?)(?:\s+STEP\s+(.+))?$",
        )
        .expect("valid regex")
        .captures(text)
        {
            let var = rewrite_expr(caps.get(1).map_or("", |m| m.as_str()));
            let start = rewrite_expr(caps.get(2).map_or("", |m| m.as_str()));
            let end = rewrite_expr(caps.get(3).map_or("", |m| m.as_str()));
            if let Some(step) = caps.get(4) {
                return (
                    vec![format!(
                        "FORSTEP({var}, {start}, {end}, {}) {{",
                        rewrite_expr(step.as_str())
                    )],
                    None,
                );
            }
            return (vec![format!("FOR({var}, {start}, {end}) {{")], None);
        }

        if Regex::new(r"(?i)^NEXT\b")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["NEXT;".to_string()], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^DIM\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            let entries = split_outside_quotes(caps.get(1).map_or("", |m| m.as_str()), ',');
            let mut lines: Vec<String> = Vec::new();
            let dim_entry_re =
                Regex::new(r"^\s*([A-Za-z][A-Za-z0-9]*\$?)\s*\((.+)\)\s*$").expect("valid regex");

            for entry in entries {
                if let Some(dim_caps) = dim_entry_re.captures(&entry) {
                    let name = dim_caps.get(1).map_or("", |m| m.as_str());
                    let size_expr = rewrite_expr(dim_caps.get(2).map_or("", |m| m.as_str()));
                    let mapped = map_var(name);
                    if name.ends_with('$') {
                        lines.push(format!("DIMS({mapped}, {size_expr});"));
                    } else {
                        lines.push(format!("DIM({mapped}, {size_expr});"));
                    }
                }
            }

            if lines.is_empty() {
                return (vec![";".to_string()], None);
            }
            return (lines, None);
        }

        if let Some(caps) = Regex::new(r"(?i)^READ\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            let names = split_outside_quotes(caps.get(1).map_or("", |m| m.as_str()), ',');
            let mut parts: Vec<String> = Vec::new();
            for name in names {
                let ident = name.trim().to_string();
                if ident.is_empty() {
                    continue;
                }
                let mapped = rewrite_expr(&ident);
                if ident.ends_with('$') {
                    parts.push(format!("READS({mapped});"));
                } else {
                    parts.push(format!("READ({mapped});"));
                }
            }
            if parts.is_empty() {
                return (vec![";".to_string()], None);
            }
            return (vec![parts.join(" ")], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^INPUT\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            let names = split_outside_quotes(caps.get(1).map_or("", |m| m.as_str()), ',');
            let mut parts: Vec<String> = Vec::new();
            for name in names {
                let ident = name.trim().to_string();
                if ident.is_empty() {
                    continue;
                }
                let mapped = rewrite_expr(&ident);
                if ident.ends_with('$') {
                    parts.push(format!("INPUTS({mapped});"));
                } else {
                    parts.push(format!("INPUT({mapped});"));
                }
            }
            if parts.is_empty() {
                return (vec![";".to_string()], None);
            }
            return (vec![parts.join(" ")], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^GOTO\s+(\d+)\s*$")
            .expect("valid regex")
            .captures(text)
        {
            return (vec![format!("GOTO({});", caps.get(1).map_or("", |m| m.as_str()))], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^GOSUB\s+(\d+)\s*$")
            .expect("valid regex")
            .captures(text)
        {
            self.gosub_counter += 1;
            let gid = self.gosub_counter;
            self.gosub_ids.push(gid);
            return (
                vec![format!(
                    "_gosub_stack.push((_ReturnAddr){gid}); GOTO({});",
                    caps.get(1).map_or("", |m| m.as_str())
                )],
                Some(format!("_R{gid}: ;")),
            );
        }

        if Regex::new(r"(?i)^RETURN\s*$")
            .expect("valid regex")
            .is_match(text)
        {
            if self.gosub_ids.is_empty() {
                return (vec!["BASIC_ERROR(ERR_ILLEGAL_QUANTITY);".to_string()], None);
            }
            let mut cases: Vec<String> = Vec::new();
            for gid in &self.gosub_ids {
                cases.push(format!("case {gid}: goto _R{gid};"));
            }
            return (
                vec![format!(
                    "{{ if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) {{ {} default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); }} }}",
                    cases.join(" ")
                )],
                None,
            );
        }

        if let Some(caps) = Regex::new(r"(?i)^RESUME\s+(\d+)\s*$")
            .expect("valid regex")
            .captures(text)
        {
            return (vec![format!("GOTO({});", caps.get(1).map_or("", |m| m.as_str()))], None);
        }

        if Regex::new(r"(?i)^RESTORE\b")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["RESTORE;".to_string()], None);
        }

        if Regex::new(r"(?i)^END\s*$")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["END;".to_string()], None);
        }

        if Regex::new(r"(?i)^STOP\s*$")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["STOP;".to_string()], None);
        }

        if Regex::new(r"(?i)^TRON\s*$")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["TRON;".to_string()], None);
        }

        if Regex::new(r"(?i)^TROFF\s*$")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec!["TROFF;".to_string()], None);
        }

        if let Some(caps) = Regex::new(r"(?i)^LET\s+(.+)$")
            .expect("valid regex")
            .captures(text)
        {
            return (
                vec![format!("LET {};", rewrite_expr(caps.get(1).map_or("", |m| m.as_str())))],
                None,
            );
        }

        if Regex::new(r"^[A-Za-z][A-Za-z0-9]*\$?\s*=")
            .expect("valid regex")
            .is_match(text)
        {
            return (vec![format!("LET {};", rewrite_expr(text))], None);
        }

        (vec![format!("{};", rewrite_expr(text))], None)
    }

    pub fn transpile(&mut self, source: &str) -> String {
        let line_re = Regex::new(r"^\s*(\d+)\s*(.*)$").expect("valid regex");
        let mut statements: Vec<BasicStatement> = Vec::new();

        for raw in source.lines() {
            if raw.trim().is_empty() {
                continue;
            }
            if let Some(caps) = line_re.captures(raw) {
                let line_num = caps
                    .get(1)
                    .map_or("0", |m| m.as_str())
                    .parse::<i32>()
                    .unwrap_or(0);
                let payload = caps.get(2).map_or("", |m| m.as_str()).trim().to_string();
                let split_statements = if payload.is_empty() {
                    vec!["".to_string()]
                } else {
                    split_outside_quotes(&payload, ':')
                };

                for stmt in split_statements {
                    statements.push(BasicStatement {
                        line: line_num,
                        statement: stmt.trim().to_string(),
                        original_line: raw.to_string(),
                    });
                }
            }
        }

        let (numeric_vars, string_vars, _, _) = collect_vars(&statements);

        let mut out: Vec<String> = vec![
            "#include \"basic.h\"".to_string(),
            "".to_string(),
            "int main() {".to_string(),
        ];

        for name in &numeric_vars {
            out.push(format!("    number {name} = 0;"));
        }
        for name in &string_vars {
            out.push(format!("    str {name};"));
        }
        if !numeric_vars.is_empty() || !string_vars.is_empty() {
            out.push("".to_string());
        }

        for stmt in &statements {
            let (generated, return_label) = self.rewrite_statement(&stmt.statement);
            if self.emit_comments {
                out.push(format!("    // {}", stmt.original_line));
            }

            if generated.len() == 1 && generated[0] == ";" {
                out.push(format!("L{}: ;", stmt.line));
                continue;
            }

            out.push(format!("L{}: BL({}); {}", stmt.line, stmt.line, generated[0]));
            for extra in generated.iter().skip(1) {
                out.push(format!("     {extra}"));
            }
            if let Some(label) = return_label {
                out.push(format!("     {label}"));
            }
        }

        if !self.data_items.is_empty() {
            out.insert(3, "".to_string());
            out.insert(
                4,
                "    // --- DATA initialization (collected from all DATA lines) ---".to_string(),
            );
            let mut init_parts: Vec<String> = Vec::new();
            for (t, v) in &self.data_items {
                if t == "num" {
                    init_parts.push(format!("DATA_NUM({v});"));
                } else {
                    init_parts.push(format!("DATA_STR({v});"));
                }
            }
            out.insert(5, format!("    {}", init_parts.join(" ")));
            out.insert(6, "".to_string());
        }

        out.push("".to_string());
        out.push("    return 0;".to_string());
        out.push("}".to_string());
        out.push("".to_string());
        out.join("\n")
    }
}

pub fn default_output_path(input_path: &std::path::Path) -> std::path::PathBuf {
    let mut output = input_path.to_path_buf();
    output.set_extension("cpp");
    output
}
