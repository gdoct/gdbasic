#include "basic.h"

int main() {
    number C = 0;
    number F = 0;

L10: BL(10); REM(CELSIUS TO FAHRENHEIT);
L20: BL(20); PRINT "ENTER CELSIUS:" SEMI NL;
L30: BL(30); INPUT(C);
L40: BL(40); LET safe_div(F = C * 9, 5 + 32);
L50: BL(50); PRINT "FAHRENHEIT:" SEMI F SEMI NL;
L60: BL(60); END;

    return 0;
}
