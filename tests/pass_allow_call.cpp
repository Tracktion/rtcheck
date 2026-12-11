#include <rtcheck.h>
#include "allow_call_functions.h"

// malloc is allowed when allowed_allocator() is within max_depth frames of it
int main()
{
    rtc::allow_call ("malloc", "allow_call_test::allowed_allocator");

    rtc::realtime_context rc;
    allow_call_test::allowed_allocator();

    return 0;
}
