#include <rtcheck.h>
#include "allow_call_functions.h"

// allowed_allocator() is two frames above malloc, so a max_depth of 1 doesn't reach it
int main()
{
    rtc::allow_call ("malloc", "allow_call_test::allowed_allocator", 1);

    rtc::realtime_context rc;
    allow_call_test::allowed_allocator();

    return 0;
}
