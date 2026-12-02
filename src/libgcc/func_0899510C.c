typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));

typedef int HItype __attribute__ ((mode (HI)));
typedef int SItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UHItype __attribute__ ((mode (HI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
        typedef UDItype fractype;
        typedef USItype halffractype;
        typedef DFtype FLO_type;
        typedef DItype intfrac;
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
}
FLO_union_type;

extern void __unpack_d (FLO_union_type *, fp_number_type *);
extern int __fpcmp_parts_d (fp_number_type *, fp_number_type *);
extern FLO_type func_0899510C (SItype);
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);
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
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);
