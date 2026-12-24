typedef float SFtype;
typedef double DFtype;

typedef short HItype;
typedef int SItype;
typedef long long DItype;
typedef unsigned short UHItype;
typedef unsigned int USItype;
typedef unsigned long long UDItype;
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
extern FLO_type __muldf3 (FLO_type, FLO_type);
static inline fp_number_type *
_fpmul_parts (fp_number_type * a,
              fp_number_type * b,
              fp_number_type * tmp)
{
  fractype low = 0;
  fractype high = 0;

  if (isnan (a))
    {
      a->sign = a->sign != b->sign;
      return a;
    }
  if (isnan (b))
    {
      b->sign = a->sign != b->sign;
      return b;
    }
  if (isinf (a))
    {
      if (iszero (b))
        return nan ();
      a->sign = a->sign != b->sign;
      return a;
    }
  if (isinf (b))
    {
      if (iszero (a))
        {
          return nan ();
        }
      b->sign = a->sign != b->sign;
      return b;
    }
  if (iszero (a))
    {
      a->sign = a->sign != b->sign;
      return a;
    }
  if (iszero (b))
    {
      b->sign = a->sign != b->sign;
      return b;
    }

  {
    USItype nl = a->fraction.ll;
    USItype nh = a->fraction.ll >> 32;
    USItype ml = b->fraction.ll;
    USItype mh = b->fraction.ll >> 32;
    UDItype pp_ll = (UDItype) ml * nl;
    UDItype pp_hl = (UDItype) mh * nl;
    UDItype pp_lh = (UDItype) ml * nh;
    UDItype pp_hh = (UDItype) mh * nh;
    UDItype res2 = 0;
    UDItype res0 = 0;
    UDItype ps_hh__ = pp_hl + pp_lh;
    if (ps_hh__ < pp_hl)
      res2 += (UDItype)1 << 32;
    pp_hl = (UDItype)(USItype)ps_hh__ << 32;
    res0 = pp_ll + pp_hl;
    if (res0 < pp_ll)
      res2++;
    res2 += (ps_hh__ >> 32) + pp_hh;
    high = res2;
    low = res0;
  }

  tmp->normal_exp = a->normal_exp + b->normal_exp + 64 - (52 + 8L);
  tmp->sign = a->sign != b->sign;
  while (high >= ((fractype)1 << (52 + 1 + 8L)))
    {
      tmp->normal_exp++;
      if (high & 1)
        {
          low >>= 1;
          low |= ((fractype)1 << 63);
        }
      high >>= 1;
    }
  while (high < ((fractype)1 << (52 + 8L)))
    {
      tmp->normal_exp--;
      high <<= 1;
      if (low & ((fractype)1 << 63))
        high |= 1;
      low <<= 1;
    }

  if (!0 && (high & 0xff) == 0x80)
    {
      if (high & (1 << 8L))
        {
          high += 0x7f + 1;
        }
      else if (low)
        {
          high += 0x7f + 1;
        }
    }
  tmp->fraction.ll = high;
  tmp->class = CLASS_NUMBER;
  return tmp;
}

FLO_type
__muldf3 (FLO_type arg_a, FLO_type arg_b)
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

  res = _fpmul_parts (&a, &b, &tmp);

  return __pack_d (res);
}
