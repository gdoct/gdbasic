#include "basic.h"

int main() {

    // --- DATA initialization (collected from all DATA lines) ---
    DATA_NUM(3); DATA_NUM(9); DATA_NUM(2); DATA_NUM(11); DATA_NUM(5); DATA_NUM(8); DATA_NUM(1); DATA_NUM(12); DATA_NUM(4); DATA_NUM(10); DATA_NUM(6); DATA_NUM(7);

    number G = 0;
    number I = 0;
    number M = 0;
    number P = 0;
    number SCORE = 0;
    number TURN = 0;
    number V = 0;

L10: BL(10); REM(TURN-BASED 1D SNAKE (CLOSEST DEMO));
L20: BL(20); REM(REAL-TIME 2D SNAKE/KEY EVENTS NOT SUPPORTED);
L30: BL(30); LET P = 6;
L40: BL(40); LET SCORE = 0;
L50: BL(50); RESTORE;
L60: BL(60); READ(G);
L70: BL(70); FOR(TURN, 1, 20) {
L80: BL(80); _gosub_stack.push((_ReturnAddr)1); GOTO(300);
     _R1: ;
L90: BL(90); PRINT "TURN" SEMI TURN SEMI NL;
L100: BL(100); PRINT "HEAD" SEMI P SEMI NL;
L110: BL(110); PRINT "FOOD" SEMI G SEMI NL;
L120: BL(120); PRINT "MOVE: -1 LEFT, 1 RIGHT" SEMI NL;
L130: BL(130); INPUT(M);
L140: BL(140); LET P = P + M;
L150: BL(150); IF(P < 1) THEN GOTO(900); ENDIF
L160: BL(160); IF(P > 12) THEN GOTO(900); ENDIF
L170: BL(170); IF(P == G) THEN _gosub_stack.push((_ReturnAddr)2); GOTO(500); ENDIF
     _R2: ;
L180: BL(180); NEXT;
L190: BL(190); PRINT "SURVIVED 20 TURNS" SEMI NL;
L200: BL(200); PRINT "SCORE" SEMI SCORE SEMI NL;
L210: BL(210); END;
L300: BL(300); FOR(I, 1, 12) {
L310: BL(310); LET V = 0;
L320: BL(320); IF(I == P) THEN LET V = 1; ENDIF
L330: BL(330); IF(I == G) THEN LET V = 2; ENDIF
L340: BL(340); PRINT V SEMI NL;
L350: BL(350); NEXT;
L360: BL(360); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L500: BL(500); LET SCORE = SCORE + 1;
L510: BL(510); READ(G);
L520: BL(520); { if (_gosub_stack.empty()) BASIC_ERROR(ERR_ILLEGAL_QUANTITY); int _r = (int)_gosub_stack.top(); _gosub_stack.pop(); switch (_r) { case 1: goto _R1; case 2: goto _R2; default: BASIC_ERROR(ERR_ILLEGAL_QUANTITY); } }
L900: BL(900); PRINT "GAME OVER" SEMI NL;
L910: BL(910); PRINT "SCORE" SEMI SCORE SEMI NL;
L920: BL(920); END;
L930: ;

    return 0;
}
