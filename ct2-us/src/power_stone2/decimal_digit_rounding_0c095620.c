/* @unit 0C095620-0C095680 +r08 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/runtime/decimal_digit_rounding.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
void FUN_0c094f20(signed char *digits, int index) {
    register signed char *place;
    signed char *cursor;
    signed char *walk;
    place = digits + index;
    if ((*place) > '4') {
        index--;
        cursor = digits + index;
        *place = '0';
        {
            signed char *saved;
            saved = cursor;
            *cursor += 1;
            cursor = *((signed char **) ((unsigned int) (&saved)));
            walk = cursor;
        }
        if (walk > digits) {
            do
            {
                if ((*walk) > '9') {
                    *cursor -= 10;
                    cursor[-1] += 1;
                }
                cursor--;
                walk--;
            }
            while (walk > digits);
        }
        if (digits[1] > '9') {
            digits[1] -= 10;
            digits[0] += 1;
        }
    }
}
