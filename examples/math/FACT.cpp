#include "basic.h"

int main() {
    number F = 0;
    number I = 0;
    number N = 0;

L10: BL(10); REM(FACTORIAL);
L20: BL(20); PRINT "ENTER N (>=0):" SEMI NL;
L30: BL(30); INPUT(N);
L40: BL(40); IF(N < 0) THEN GOTO(200); ENDIF
L50: BL(50); LET F = 1;
L60: BL(60); FOR(I, 1, N) {
L70: BL(70); LET F = F * I;
L80: BL(80); NEXT;
L90: BL(90); PRINT "FACTORIAL:" SEMI F SEMI NL;
L100: BL(100); END;
L200: BL(200); PRINT "N MUST BE >= 0" SEMI NL;
L210: BL(210); END;

    return 0;
}
