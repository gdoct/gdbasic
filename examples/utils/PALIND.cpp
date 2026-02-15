#include "basic.h"

int main() {
    number I = 0;
    str s_R;
    str s_W;

L10: BL(10); REM(PALINDROME CHECKER);
L20: BL(20); PRINT "ENTER A WORD:" SEMI NL;
L30: BL(30); INPUTS(s_W);
L40: BL(40); LET s_R ="";
L50: BL(50); FORSTEP(I, LEN(s_W), 1, -1) {
L60: BL(60); LET s_R = s_R + MID(s_W, I, 1);
L70: BL(70); NEXT;
L80: BL(80); PRINT "WORD" SEMI s_W SEMI NL;
L90: BL(90); IF(s_W == s_R) THEN PRINT "PALINDROME" SEMI NL; ENDIF
L100: BL(100); IF(s_W != s_R) THEN PRINT "NOT PALINDROME" SEMI NL; ENDIF
L110: BL(110); END;

    return 0;
}
