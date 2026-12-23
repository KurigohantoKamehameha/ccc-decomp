extern "C" int Gauge_Release(int);
extern "C" int StatusMenu_ReleaseServantGauges(int p0){ Gauge_Release((p0 + 1904)); int r1 = Gauge_Release((p0 + 1840)); return r1; }
