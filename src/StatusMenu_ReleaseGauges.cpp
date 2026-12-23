extern "C" int Gauge_Release(int);
extern "C" int StatusMenu_ReleaseGauges(int p0){ Gauge_Release((p0 + 624)); int r1 = Gauge_Release((p0 + 560)); return r1; }
