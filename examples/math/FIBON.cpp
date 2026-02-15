#include "basic.h"

int main() {
    number A = 0;
    number B = 0;
    number C = 0;
    number I = 0;
    number N = 0;

L10: BL(10); REM(FIBONACCI SEQUENCE);
L20: BL(20); PRINT "HOW MANY TERMS?" SEMI NL;
L30: BL(30); INPUT(N);
L40: BL(40); LET A = 0;
L50: BL(50); LET B = 1;
L60: BL(60); FOR(I, 1, N) {
L70: BL(70); PRINT A SEMI NL;
L80: BL(80); LET C = A + B;
L90: BL(90); LET A = B;
L100: BL(100); LET B = C;
L110: BL(110); NEXT;
L120: BL(120); END;

    return 0;
}
