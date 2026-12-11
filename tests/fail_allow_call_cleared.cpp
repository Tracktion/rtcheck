#include <rtcheck.h>
#include "allow_call_functions.h"

// clear_allowed_calls() removes previously allowed calls
int main()
{
    rtc::allow_call ("malloc", "allow_call_test::allowed_allocator");
    rtc::clear_allowed_calls();

    rtc::realtime_context rc;
    allow_call_test::allowed_allocator();

    return 0;
}
