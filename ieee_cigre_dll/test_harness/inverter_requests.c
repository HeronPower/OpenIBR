#include "inverter_requests.h"
#include <stdlib.h>

/* In scripted sweep mode (HARNESS_SWEEP=1) the dispatch is a constant HARNESS_P_KW kilowatts (default 1000)
 * from t = 0.5 s instead of the built-in profile. */
static double env_or(const char *k, double d) { const char *v = getenv(k); return v ? atof(v) : d; }

InverterRequests inverter_requests(double t)
{
    InverterRequests r;

    (void)t;

    /* Enabled throughout: dispatch 500 kW from t=3s (after the fault
     * scenario in ac_network.c starts, see there for exact timing) to
     * t=26s, then reverse to -500 kW after t=28s to exercise power-flow
     * reversal, zero otherwise. */
    r.enable     = 1.0;
    static int init = 0, sweep_on = 0;
    static double p_sweep = 0.0;
    if (!init) { init = 1; sweep_on = env_or("HARNESS_SWEEP", 0.0) > 0.5; p_sweep = env_or("HARNESS_P_KW", 1000.0) * 1e3; }
    if (sweep_on) r.P_request = (t > 0.5 ? p_sweep : 0.0);
    else          r.P_request = (t>3.0  && t<26.0 ? 500e3 : 0.0) + (t>28.0 ? -500e3 : 0.0);
    r.Q_request  = 0.0;
    r.P_lim_high = 1.0e6;
    r.P_lim_low  = -1.0e6;

    return r;
}
