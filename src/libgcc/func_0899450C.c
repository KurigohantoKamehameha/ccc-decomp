/* 0x0899450C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
# 1 "fp-bit.c"
# 1 "<built-in>"
# 1 "<command line>"
# 1 "fp-bit.c"
# 46 "fp-bit.c"
# 1 "inc/tconfig.h" 1
# 47 "fp-bit.c" 2
# 1 "fp-bit.h" 1
# 94 "fp-bit.h"
typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));




typedef int HItype __attribute__ ((mode (HI)));
typedef int SItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
# 112 "fp-bit.h"
typedef unsigned int UHItype __attribute__ ((mode (HI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
# 192 "fp-bit.h"
        typedef USItype fractype;
        typedef UHItype halffractype;
        typedef SFtype FLO_type;
        typedef SItype intfrac;
# 343 "fp-bit.h"
typedef enum
{
  CLASS_SNAN,
  CLASS_QNAN,
  CLASS_ZERO,
  CLASS_NUMBER,
  CLASS_INFINITY
} fp_class_type;

typedef struct
{





  fp_class_type class;
  unsigned int sign;
  int normal_exp;


  union
    {
      fractype ll;
      halffractype l[2];
    } fraction;
} fp_number_type;

typedef union
{
  FLO_type value;
  fractype value_raw;
# 411 "fp-bit.h"
}
FLO_union_type;







extern void __unpack_f (FLO_union_type *, fp_number_type *);
# 435 "fp-bit.h"
extern int __fpcmp_parts_f (fp_number_type *, fp_number_type *);
# 500 "fp-bit.h"
extern DFtype __make_dp (fp_class_type, unsigned int, int, UDItype);

extern DFtype func_0899450C (SFtype);
# 48 "fp-bit.c" 2
# 138 "fp-bit.c"
extern const fp_number_type __thenan_sf;




__inline__
static fp_number_type *
nan (void)
{




  return (fp_number_type *) (& __thenan_sf);



}

__inline__
static int
isnan ( fp_number_type * x)
{
  return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

__inline__
static int
isinf ( fp_number_type * x)
{
  return x->class == CLASS_INFINITY;
}



__inline__
static int
iszero ( fp_number_type * x)
{
  return x->class == CLASS_ZERO;
}

__inline__
static void
flip_sign ( fp_number_type * x)
{
  x->sign = !x->sign;
}

extern FLO_type __pack_f ( fp_number_type * );
# 1463 "fp-bit.c"
DFtype
func_0899450C (SFtype arg_a)
{
  fp_number_type in;
  FLO_union_type au;

  au.value = arg_a;
  __unpack_f (&au, &in);

  return __make_dp (in.class, in.sign, in.normal_exp,
                    ((UDItype) in.fraction.ll) << (52+8-(23+7)));
}

