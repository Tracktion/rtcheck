#include <rtcheck.h>
#include <cstdlib>
#include <string>

namespace
{
    struct recorded_violations
    {
        int count = 0;
        std::string function_name, stack_trace;
    };

    void record_violation (const rtc::violation& v, void* user_data)
    {
        auto& rv = *static_cast<recorded_violations*> (user_data);
        ++rv.count;
        rv.function_name = v.function_name;  // Allocating here must not cause another violation
        rv.stack_trace = v.stack_trace;
    }
}

int main()
{
    recorded_violations rv;
    rtc::set_error_mode (rtc::error_mode::cont);
    rtc::set_error_handler (record_violation, &rv);

    {
        rtc::realtime_context rc;
        [[ maybe_unused ]] volatile auto res = malloc (1024);
    }

    rtc::set_error_handler (nullptr);

    if (rv.count != 1)              return 1;
    if (rv.function_name != "malloc") return 2;
    if (rv.stack_trace.empty())     return 3;

    return 0;
}
