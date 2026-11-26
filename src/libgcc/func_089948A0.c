/* 0x089948A0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fpsp-stack-align16. */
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


extern FLO_type func_089948A0 (FLO_type, FLO_type);
extern FLO_type __subdf3 (FLO_type, FLO_type);
# 435 "fp-bit.h"
extern int __fpcmp_parts_d (fp_number_type *, fp_number_type *);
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
# 549 "fp-bit.c"
static fp_number_type *
_fpadd_parts (fp_number_type * a,
              fp_number_type * b,
              fp_number_type * tmp)
{
  intfrac tfraction;


  int a_normal_exp;
  int b_normal_exp;
  fractype a_fraction;
  fractype b_fraction;

  if (isnan (a))
    {
      return a;
    }
  if (isnan (b))
    {
      return b;
    }
  if (isinf (a))
    {

      if (isinf (b) && a->sign != b->sign)
        return nan ();
      return a;
    }
  if (isinf (b))
    {
      return b;
    }
  if (iszero (b))
    {
      if (iszero (a))
        {
          *tmp = *a;
          tmp->sign = a->sign & b->sign;
          return tmp;
        }
      return a;
    }
  if (iszero (a))
    {
      return b;
    }



  {
    int diff;

    a_normal_exp = a->normal_exp;
    b_normal_exp = b->normal_exp;
    a_fraction = a->fraction.ll;
    b_fraction = b->fraction.ll;

    diff = a_normal_exp - b_normal_exp;

    if (diff < 0)
      diff = -diff;
    if (diff < 64)
      {

        while (a_normal_exp > b_normal_exp)
          {
            b_normal_exp++;
            { b_fraction = (b_fraction & 1) | (b_fraction >> 1); };
          }
        while (b_normal_exp > a_normal_exp)
          {
            a_normal_exp++;
            { a_fraction = (a_fraction & 1) | (a_fraction >> 1); };
          }
      }
    else
      {

        if (a_normal_exp > b_normal_exp)
          {
            b_normal_exp = a_normal_exp;
            b_fraction = 0;
          }
        else
          {
            a_normal_exp = b_normal_exp;
            a_fraction = 0;
          }
      }
  }

  if (a->sign != b->sign)
    {
      if (a->sign)
        {
          tfraction = -a_fraction + b_fraction;
        }
      else
        {
          tfraction = a_fraction - b_fraction;
        }
      if (tfraction >= 0)
        {
          tmp->sign = 0;
          tmp->normal_exp = a_normal_exp;
          tmp->fraction.ll = tfraction;
        }
      else
        {
          tmp->sign = 1;
          tmp->normal_exp = a_normal_exp;
          tmp->fraction.ll = -tfraction;
        }


      while (tmp->fraction.ll < ((fractype)1<<(52 +8L)) && tmp->fraction.ll)
        {
          tmp->fraction.ll <<= 1;
          tmp->normal_exp--;
        }
    }
  else
    {
      tmp->sign = a->sign;
      tmp->normal_exp = a_normal_exp;
      tmp->fraction.ll = a_fraction + b_fraction;
    }
  tmp->class = CLASS_NUMBER;



  if (tmp->fraction.ll >= ((fractype)1<<(52 +1+8L)))
    {
      { tmp->fraction.ll = (tmp->fraction.ll & 1) | (tmp->fraction.ll >> 1); };
      tmp->normal_exp++;
    }
  return tmp;

}

FLO_type
func_089948A0 (FLO_type arg_a, FLO_type arg_b)
{
  fp_number_type a;
  fp_number_type b;
  fp_number_type tmp;
  fp_number_type *res;
  FLO_union_type au, bu;

  au.value = arg_a;
  bu.value = arg_b;

  __unpack_d (&au, &a);
  __unpack_d (&bu, &b);

  res = _fpadd_parts (&a, &b, &tmp);

  return __pack_d (res);
}

FLO_type
__subdf3 (FLO_type arg_a, FLO_type arg_b)
{
  fp_number_type a;
  fp_number_type b;
  fp_number_type tmp;
  fp_number_type *res;
  FLO_union_type au, bu;

  au.value = arg_a;
  bu.value = arg_b;

  __unpack_d (&au, &a);
  __unpack_d (&bu, &b);

  b.sign ^= 1;

  res = _fpadd_parts (&a, &b, &tmp);

  return __pack_d (res);
}
# 1497 "fp-bit.c"
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);

