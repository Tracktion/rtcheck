#include <rtcheck.h>
#include "allow_call_functions.h"

// Allowing one caller doesn't allow the same function from another caller
int main()
{
    rtc::allow_call ("malloc", "allow_call_test::allowed_allocator");

    rtc::realtime_context rc;
    allow_call_test::other_allocator();

    return 0;
}
