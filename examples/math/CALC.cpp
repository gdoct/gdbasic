#include "basic.h"

int main() {
    number A = 0;
    number B = 0;
    number OP = 0;
    number R = 0;

L10: BL(10); REM(SIMPLE CALCULATOR);
L20: BL(20); PRINT "1=ADD 2=SUB 3=MUL 4=DIV" SEMI NL;
L30: BL(30); INPUT(OP);
L40: BL(40); PRINT "ENTER FIRST NUMBER:" SEMI NL;
L50: BL(50); INPUT(A);
L60: BL(60); PRINT "ENTER SECOND NUMBER:" SEMI NL;
L70: BL(70); INPUT(B);
L80: BL(80); switch ((int)OP) { case 1: _gosub_stack.push((_ReturnAddr)1); GOTO(200); case 2: _gosub_stack.push((_ReturnAddr)2); GOTO(300); case 3: _gosub_stack.push((_ReturnAddr)3); GOTO(400); case 4: _gosub_stack.push((_ReturnAddr)4); GOTO(500); default: break; };
     _R1: ;
     _R2: ;
     _R3: ;
     _R4: ;
L90: BL(90); IF(OP < 1) THEN GOTO(700); ENDIF
L100: BL(100); IF(OP > 4) THEN GOTO(700); ENDIF
L110: BL(110); PRINT "RESULT:" SEMI R SEMI NL;
L120: BL(120); END;
L200: BL(200); LET R = A + B;
L210: BL(210); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L300: BL(300); LET R = A - B;
L310: BL(310); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L400: BL(400); LET R = A * B;
L410: BL(410); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L500: BL(500); IF(B == 0) THEN GOTO(520); ENDIF
L510: BL(510); LET safe_div(R = A, B);
L515: BL(515); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L520: BL(520); PRINT "DIVISION BY ZERO" SEMI NL;
L530: BL(530); STOP;
L700: BL(700); PRINT "INVALID OPERATION" SEMI NL;
L710: BL(710); END;

    return 0;
}
