#include "basic.h"

int main() {
    number BAD = 0;
    number C1 = 0;
    number C2 = 0;
    number C3 = 0;
    number C4 = 0;
    number C5 = 0;
    number C6 = 0;
    number C7 = 0;
    number C8 = 0;
    number C9 = 0;
    number M = 0;
    number P = 0;
    number Q = 0;
    number S = 0;
    number T = 0;
    number W = 0;

L10: BL(10); REM(TIC TAC TOE (2 PLAYERS, 1-9 CELLS));
L20: BL(20); LET C1 = 0;
L30: BL(30); LET C2 = 0;
L40: BL(40); LET C3 = 0;
L50: BL(50); LET C4 = 0;
L60: BL(60); LET C5 = 0;
L70: BL(70); LET C6 = 0;
L80: BL(80); LET C7 = 0;
L90: BL(90); LET C8 = 0;
L100: BL(100); LET C9 = 0;
L110: BL(110); LET T = 1;
L120: BL(120); LET P = 1;
L130: BL(130); IF(T > 9) THEN GOTO(900); ENDIF
L140: BL(140); PRINT "BOARD:" SEMI NL;
L150: BL(150); PRINT C1 SEMI C2 SEMI C3 SEMI NL;
L160: BL(160); PRINT C4 SEMI C5 SEMI C6 SEMI NL;
L170: BL(170); PRINT C7 SEMI C8 SEMI C9 SEMI NL;
L180: BL(180); PRINT "PLAYER" SEMI P SEMI " MOVE (1-9)" SEMI NL;
L190: BL(190); INPUT(M);
L200: BL(200); LET BAD = 0;
L210: BL(210); IF(M < 1) THEN LET BAD = 1; ENDIF
L220: BL(220); IF(M > 9) THEN LET BAD = 1; ENDIF
L230: BL(230); IF(BAD == 1) THEN GOTO(780); ENDIF
L240: BL(240); switch ((int)M) { case 1: _gosub_stack.push((_ReturnAddr)1); GOTO(1000); case 2: _gosub_stack.push((_ReturnAddr)2); GOTO(1030); case 3: _gosub_stack.push((_ReturnAddr)3); GOTO(1060); case 4: _gosub_stack.push((_ReturnAddr)4); GOTO(1090); case 5: _gosub_stack.push((_ReturnAddr)5); GOTO(1120); case 6: _gosub_stack.push((_ReturnAddr)6); GOTO(1150); case 7: _gosub_stack.push((_ReturnAddr)7); GOTO(1180); case 8: _gosub_stack.push((_ReturnAddr)8); GOTO(1210); case 9: _gosub_stack.push((_ReturnAddr)9); GOTO(1240); default: break; };
     _R1: ;
     _R2: ;
     _R3: ;
     _R4: ;
     _R5: ;
     _R6: ;
     _R7: ;
     _R8: ;
     _R9: ;
L250: BL(250); IF(BAD == 1) THEN GOTO(810); ENDIF
L260: BL(260); _gosub_stack.push((_ReturnAddr)10); GOTO(2000);
     _R10: ;
L270: BL(270); IF(W == 1) THEN GOTO(850); ENDIF
L280: BL(280); IF(P == 1) THEN GOTO(310); ENDIF
L290: BL(290); LET P = 1;
L300: BL(300); GOTO(320);
L310: BL(310); LET P = 2;
L320: BL(320); LET T = T + 1;
L330: BL(330); GOTO(130);
L780: BL(780); PRINT "INVALID MOVE" SEMI NL;
L790: BL(790); GOTO(180);
L810: BL(810); PRINT "CELL TAKEN" SEMI NL;
L820: BL(820); GOTO(180);
L850: BL(850); PRINT "PLAYER" SEMI P SEMI " WINS" SEMI NL;
L860: BL(860); END;
L900: BL(900); PRINT "DRAW" SEMI NL;
L910: BL(910); END;
L1000: BL(1000); IF(C1 != 0) THEN LET BAD = 1; ENDIF
L1010: BL(1010); IF(C1 == 0) THEN LET C1 = P; ENDIF
L1020: BL(1020); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1030: BL(1030); IF(C2 != 0) THEN LET BAD = 1; ENDIF
L1040: BL(1040); IF(C2 == 0) THEN LET C2 = P; ENDIF
L1050: BL(1050); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1060: BL(1060); IF(C3 != 0) THEN LET BAD = 1; ENDIF
L1070: BL(1070); IF(C3 == 0) THEN LET C3 = P; ENDIF
L1080: BL(1080); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1090: BL(1090); IF(C4 != 0) THEN LET BAD = 1; ENDIF
L1100: BL(1100); IF(C4 == 0) THEN LET C4 = P; ENDIF
L1110: BL(1110); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1120: BL(1120); IF(C5 != 0) THEN LET BAD = 1; ENDIF
L1130: BL(1130); IF(C5 == 0) THEN LET C5 = P; ENDIF
L1140: BL(1140); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1150: BL(1150); IF(C6 != 0) THEN LET BAD = 1; ENDIF
L1160: BL(1160); IF(C6 == 0) THEN LET C6 = P; ENDIF
L1170: BL(1170); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1180: BL(1180); IF(C7 != 0) THEN LET BAD = 1; ENDIF
L1190: BL(1190); IF(C7 == 0) THEN LET C7 = P; ENDIF
L1200: BL(1200); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1210: BL(1210); IF(C8 != 0) THEN LET BAD = 1; ENDIF
L1220: BL(1220); IF(C8 == 0) THEN LET C8 = P; ENDIF
L1230: BL(1230); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L1240: BL(1240); IF(C9 != 0) THEN LET BAD = 1; ENDIF
L1250: BL(1250); IF(C9 == 0) THEN LET C9 = P; ENDIF
L1260: BL(1260); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L2000: BL(2000); LET W = 0;
L2010: BL(2010); LET S = C1 + C2 + C3;
L2020: BL(2020); LET Q = C1 * C2 * C3;
L2030: BL(2030); IF(S != 3 * P) THEN GOTO(2060); ENDIF
L2040: BL(2040); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2050: BL(2050); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2060: BL(2060); LET S = C4 + C5 + C6;
L2070: BL(2070); LET Q = C4 * C5 * C6;
L2080: BL(2080); IF(S != 3 * P) THEN GOTO(2110); ENDIF
L2090: BL(2090); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2100: BL(2100); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2110: BL(2110); LET S = C7 + C8 + C9;
L2120: BL(2120); LET Q = C7 * C8 * C9;
L2130: BL(2130); IF(S != 3 * P) THEN GOTO(2160); ENDIF
L2140: BL(2140); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2150: BL(2150); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2160: BL(2160); LET S = C1 + C4 + C7;
L2170: BL(2170); LET Q = C1 * C4 * C7;
L2180: BL(2180); IF(S != 3 * P) THEN GOTO(2210); ENDIF
L2190: BL(2190); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2200: BL(2200); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2210: BL(2210); LET S = C2 + C5 + C8;
L2220: BL(2220); LET Q = C2 * C5 * C8;
L2230: BL(2230); IF(S != 3 * P) THEN GOTO(2260); ENDIF
L2240: BL(2240); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2250: BL(2250); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2260: BL(2260); LET S = C3 + C6 + C9;
L2270: BL(2270); LET Q = C3 * C6 * C9;
L2280: BL(2280); IF(S != 3 * P) THEN GOTO(2310); ENDIF
L2290: BL(2290); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2300: BL(2300); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2310: BL(2310); LET S = C1 + C5 + C9;
L2320: BL(2320); LET Q = C1 * C5 * C9;
L2330: BL(2330); IF(S != 3 * P) THEN GOTO(2360); ENDIF
L2340: BL(2340); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2350: BL(2350); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2360: BL(2360); LET S = C3 + C5 + C7;
L2370: BL(2370); LET Q = C3 * C5 * C7;
L2380: BL(2380); IF(S != 3 * P) THEN GOTO(2410); ENDIF
L2390: BL(2390); IF(Q == P * P * P) THEN LET W = 1; ENDIF
L2400: BL(2400); IF(W == 1) THEN { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }; ENDIF
L2410: BL(2410); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; case 3: goto _R3; case 4: goto _R4; case 5: goto _R5; case 6: goto _R6; case 7: goto _R7; case 8: goto _R8; case 9: goto _R9; case 10: goto _R10; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }

    return 0;
}
