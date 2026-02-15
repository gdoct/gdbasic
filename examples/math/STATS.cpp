#include "basic.h"

int main() {
    number BESTC = 0;
    number C = 0;
    number I = 0;
    number J = 0;
    number MEAN = 0;
    number MEDIAN = 0;
    number MODE = 0;
    number S = 0;
    number T = 0;

L10: BL(10); REM(BASIC STATISTICS (MEAN, MEDIAN, MODE));
L20: BL(20); DIM(A, 5);
L30: BL(30); LET S = 0;
L40: BL(40); FOR(I, 1, 5) {
L50: BL(50); INPUT(A[I]);
L60: BL(60); LET S = S + A[I];
L70: BL(70); NEXT;
L80: BL(80); FOR(I, 1, 4) {
L90: BL(90); FOR(J, 1, 4) {
L100: BL(100); IF(A[J] > A[J + 1]) THEN _gosub_stack.push((_ReturnAddr)1); GOTO(300); ENDIF
     _R1: ;
L110: BL(110); NEXT;
L120: BL(120); NEXT;
L130: BL(130); LET safe_div(MEAN = S, 5);
L140: BL(140); LET MEDIAN = A[3];
L150: BL(150); LET BESTC = 0;
L160: BL(160); LET MODE = A[1];
L170: BL(170); FOR(I, 1, 5) {
L180: BL(180); LET C = 0;
L190: BL(190); FOR(J, 1, 5) {
L200: BL(200); IF(A[J] == A[I]) THEN LET C = C + 1; ENDIF
L210: BL(210); NEXT;
L220: BL(220); IF(C > BESTC) THEN _gosub_stack.push((_ReturnAddr)2); GOTO(340); ENDIF
     _R2: ;
L230: BL(230); NEXT;
L240: BL(240); PRINT "MEAN" SEMI MEAN SEMI NL;
L250: BL(250); PRINT "MEDIAN" SEMI MEDIAN SEMI NL;
L260: BL(260); PRINT "MODE" SEMI MODE SEMI NL;
L270: BL(270); END;
L300: BL(300); LET T = A[J];
L310: BL(310); LET A[J] = A[J + 1];
L320: BL(320); LET A[J + 1] = T;
L330: BL(330); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L340: BL(340); LET BESTC = C;
L350: BL(350); LET MODE = A[I];
L360: BL(360); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }

    return 0;
}
