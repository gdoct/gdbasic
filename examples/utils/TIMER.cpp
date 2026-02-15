#include "basic.h"

int main() {
    number T = 0;

L10: BL(10); REM(COUNTDOWN TIMER);
L20: BL(20); PRINT "START NUMBER:" SEMI NL;
L30: BL(30); INPUT(T);
L40: BL(40); PRINT T SEMI NL;
L50: BL(50); LET T = T - 1;
L60: BL(60); IF(T >= 0) THEN GOTO(40); ENDIF
L70: BL(70); PRINT "DONE" SEMI NL;
L80: BL(80); END;

    return 0;
}
