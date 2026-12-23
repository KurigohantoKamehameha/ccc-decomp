template<class T> struct V { T v; V(T x) : v(x) {} };
struct P { char p[0x23E]; short f23E; };
extern "C" P *ParticlePool_Take(int); extern "C" int Particle_Setup(P *, int); extern "C" void ParticlePool_FreeParticle(P *);
extern "C" int ParticlePool_New(int k){ V<int> h(k); P *p = ParticlePool_Take(h.v); int kk = h.v; if (p) { if (Particle_Setup(p, kk)) return p->f23E; ParticlePool_FreeParticle(p); } return -1; }
