#include "basic.h"

int main() {
    number Q = 0;

L10: BL(10); REM(SIMPLE CHATBOT WITH PREDEFINED RESPONSES);
L20: BL(20); PRINT "0=QUIT 1=HELLO 2=HELP 3=JOKE 4=BYE" SEMI NL;
L30: BL(30); INPUT(Q);
L40: BL(40); IF(Q == 0) THEN END; ENDIF
L50: BL(50); IF(Q < 1) THEN GOTO(20); ENDIF
L60: BL(60); IF(Q > 4) THEN GOTO(20); ENDIF
L70: BL(70); switch ((int)Q) { case 1: _gosub_stack.push((_ReturnAddr)1); GOTO(300); case 2: _gosub_stack.push((_ReturnAddr)2); GOTO(400); case 3: _gosub_stack.push((_ReturnAddr)3); GOTO(500); case 4: _gosub_stack.push((_ReturnAddr)4); GOTO(600); default: break; };
     _R1: ;
     _R2: ;
     _R3: ;
     _R4: ;
L80: BL(80); GOTO(20);
L300: BL(300); PRINT "HI THERE!" SEMI NL;
L310: BL(310); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L400: BL(400); PRINT "TRY CHOOSING A NUMBER FROM THE MENU." SEMI NL;
L410: BL(410); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L500: BL(500); PRINT "I ONLY KNOW BASIC JOKES." SEMI NL;
L510: BL(510); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L600: BL(600); PRINT "GOODBYE!" SEMI NL;
L610: BL(610); END;

    return 0;
}
