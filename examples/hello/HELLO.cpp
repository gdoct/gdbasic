#include "basic.h"

int main() {
    number X = 0;

L10: BL(10); LET X = 1;
L20: BL(20); PRINT "HELLO, WORLD!" SEMI NL;
L30: BL(30); LET X = X + 1;
L40: BL(40); IF(X <= 10) THEN GOTO(20); ENDIF
L50: BL(50); END;

    return 0;
}
