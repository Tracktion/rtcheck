#include <rtcheck.h>
#include <cstdlib>

// The handler doesn't stop error_mode::exit from exiting after it returns
int main()
{
    rtc::set_error_handler ([] (const rtc::violation&, void*) {});

    rtc::realtime_context rc;
    [[ maybe_unused ]] volatile auto res = malloc (1024);

    return 0;
}
