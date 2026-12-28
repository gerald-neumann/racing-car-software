#include <string.h>

#include "display/display_value.h"
#include "tests/check.h"

/* JM0KYJE */
static void Display_ShowsDashes_WhenValueIsOlderThan200Ms(void)
{
    char text[DISPLAY_TEXT_SIZE];

    display_value_format(text, 200, 200U);
    CHECK(strcmp(text, "200") == 0);
    display_value_format(text, 200, 201U);
    CHECK(strcmp(text, "---") == 0);
}

int main(void)
{
    RUN(Display_ShowsDashes_WhenValueIsOlderThan200Ms);
    return EXIT_SUCCESS;
}
