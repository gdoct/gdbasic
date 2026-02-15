#include "basic.h"

int main() {

    // --- DATA initialization (collected from all DATA lines) ---
    DATA_STR("BUY_MILK"); DATA_STR("WRITE_CODE"); DATA_STR("WALK_DOG");

    str s_T1;
    str s_T2;
    str s_T3;

L10: BL(10); REM(SIMPLE TO-DO LIST MANAGER);
L20: BL(20); _gosub_stack.push((_ReturnAddr)1); GOTO(100);
     _R1: ;
L30: BL(30); _gosub_stack.push((_ReturnAddr)2); GOTO(200);
     _R2: ;
L40: BL(40); END;
L100: ;
L110: BL(110); READS(s_T1); READS(s_T2); READS(s_T3);
L120: BL(120); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L200: BL(200); PRINT "TO-DO LIST" SEMI NL;
L210: BL(210); PRINT "1." SEMI s_T1 SEMI NL;
L220: BL(220); PRINT "2." SEMI s_T2 SEMI NL;
L230: BL(230); PRINT "3." SEMI s_T3 SEMI NL;
L240: BL(240); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }

    return 0;
}
