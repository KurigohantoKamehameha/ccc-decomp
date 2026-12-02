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
extern SItype func_089951E8 (FLO_type);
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
SItype
func_089951E8 (FLO_type arg_a)
{
  fp_number_type a;
  SItype tmp;
  FLO_union_type au;

  au.value = arg_a;
  __unpack_d (&au, &a);

  if (iszero (&a))
    return 0;
  if (isnan (&a))
    return 0;

  if (isinf (&a))
    return a.sign ? (-((SItype) ((~(USItype)0) >> 1)))-1 : ((SItype) ((~(USItype)0) >> 1));

  if (a.normal_exp < 0)
    return 0;
  if (a.normal_exp > (4 * 8) - 2)
    return a.sign ? (-((SItype) ((~(USItype)0) >> 1)))-1 : ((SItype) ((~(USItype)0) >> 1));
  tmp = a.fraction.ll >> ((52 + 8L) - a.normal_exp);
  return a.sign ? (-tmp) : (tmp);
}
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype);
