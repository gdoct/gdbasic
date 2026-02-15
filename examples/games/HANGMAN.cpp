#include "basic.h"

int main() {

    // --- DATA initialization (collected from all DATA lines) ---
    DATA_STR("BASIC");

    number T = 0;
    str s_G;
    str s_W;

L10: BL(10); REM(SIMPLE HANGMAN (GUESS WHOLE WORD));
L20: ;
L30: BL(30); READS(s_W);
L40: BL(40); LET T = 6;
L50: BL(50); PRINT "GUESS THE WORD" SEMI NL;
L60: BL(60); PRINT "ATTEMPTS LEFT:" SEMI T SEMI NL;
L70: BL(70); INPUTS(s_G);
L80: BL(80); IF(s_G == s_W) THEN GOTO(200); ENDIF
L90: BL(90); LET T = T - 1;
L100: BL(100); IF(T > 0) THEN GOTO(60); ENDIF
L110: BL(110); PRINT "YOU LOSE. WORD WAS " SEMI s_W SEMI NL;
L120: BL(120); END;
L200: BL(200); PRINT "YOU WIN!" SEMI NL;
L210: BL(210); END;

    return 0;
}
