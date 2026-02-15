#include "basic.h"

int main() {
    number A = 0;
    number B = 0;
    number H = 0;
    number R = 0;
    number SH = 0;
    number W = 0;

L10: BL(10); REM(AREA CALCULATOR FOR SHAPES);
L20: BL(20); FOR(SH, 1, 3) {
L30: BL(30); switch ((int)SH) { case 1: _gosub_stack.push((_ReturnAddr)1); GOTO(100); case 2: _gosub_stack.push((_ReturnAddr)2); GOTO(200); case 3: _gosub_stack.push((_ReturnAddr)3); GOTO(300); default: break; };
     _R1: ;
     _R2: ;
     _R3: ;
L40: BL(40); NEXT;
L50: BL(50); END;
L100: BL(100); LET W = 4;
L110: BL(110); LET H = 3;
L120: BL(120); LET A = W * H;
L130: BL(130); PRINT "RECTANGLE AREA" SEMI A SEMI NL;
L140: BL(140); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L200: BL(200); LET R = 2;
L210: BL(210); LET A = 3.14159 * R * R;
L220: BL(220); PRINT "CIRCLE AREA" SEMI A SEMI NL;
L230: BL(230); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L300: BL(300); LET B = 6;
L310: BL(310); LET H = 5;
L320: BL(320); LET safe_div(A = B * H, 2);
L330: BL(330); PRINT "TRIANGLE AREA" SEMI A SEMI NL;
L340: BL(340); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }

    return 0;
}
