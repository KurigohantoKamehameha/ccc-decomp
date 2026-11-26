/* 0x0899510C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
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
# 215 "fp-bit.h"
        typedef UDItype fractype;
        typedef USItype halffractype;
        typedef DFtype FLO_type;
        typedef DItype intfrac;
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





  halffractype words[2];
# 411 "fp-bit.h"
}
FLO_union_type;







extern void __unpack_d (FLO_union_type *, fp_number_type *);
# 435 "fp-bit.h"
extern int __fpcmp_parts_d (fp_number_type *, fp_number_type *);
# 474 "fp-bit.h"
extern FLO_type func_0899510C (SItype);
# 511 "fp-bit.h"
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);
# 48 "fp-bit.c" 2
# 140 "fp-bit.c"
extern const fp_number_type __thenan_df;


__inline__
static fp_number_type *
nan (void)
{






  return (fp_number_type *) (& __thenan_df);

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

extern FLO_type __pack_d ( fp_number_type * );
# 1284 "fp-bit.c"
FLO_type
func_0899510C (SItype arg_a)
{
  fp_number_type in;

  in.class = CLASS_NUMBER;
  in.sign = arg_a < 0;
  if (!arg_a)
    {
      in.class = CLASS_ZERO;
    }
  else
    {
      in.normal_exp = 52 + 8L;
      if (in.sign)
        {


          if (arg_a == (- ((SItype) ((~(USItype)0) >> 1)) - 1))
            {
              return (FLO_type)(- ((SItype) ((~(USItype)0) >> 1)) - 1);
            }
          in.fraction.ll = (-arg_a);
        }
      else
        in.fraction.ll = arg_a;

      while (in.fraction.ll < ((fractype)1 << (52 + 8L)))
        {
          in.fraction.ll <<= 1;
          in.normal_exp -= 1;
        }
    }
  return __pack_d (&in);
}
# 1497 "fp-bit.c"
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);

