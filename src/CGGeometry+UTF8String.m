#import "CGGeometry+UTF8String.h"

#import "import-private.h"

// TODO: is this a good idea, to make it variable ?
#define CGUTF8StringPrecision   2


// MEMO: the coding with respect to 0 is somewhat counterintuitive, but 
// at least for glibc this will produce numbers with precision as expected.
// You might ifdef for different platforms or C libraries.
//
// The g_width calculates the number to pass for precision to %g, which 
// includes the number of leading integer digits if non-zero (sic)
//
static int   g_width( double num, int precision) 
{
   // Handle negative numbers
   num = fabs(num);
    
   if( num == 0) 
      return( precision);
    
    // For numbers >= 1, log10(num) + 1 gives the digit count
    // For numbers < 1, the integer part is 0, so return 1
    return( num < 1 ? precision : (int) log10( num) + 1 + precision);
}


char   *CGFloat2UTF8String( CGFloat2 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g", 
                            g_width( value.v0, CGUTF8StringPrecision),
                            value.v0,
                            g_width( value.v1, CGUTF8StringPrecision),
                            value.v1);
   return( s);
}


char   *CGFloat3UTF8String( CGFloat3 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g %.*g",
                            g_width( value.v0, CGUTF8StringPrecision),
                            value.v0,
                            g_width( value.v1, CGUTF8StringPrecision),
                            value.v1,
                            g_width( value.v2, CGUTF8StringPrecision),
                            value.v2);
   return( s);
}



char   *CGFloat4UTF8String( CGFloat4 value)
{
   auto char  *s;

   s = MulleObjC_asprintf( "%.*g %.*g %.*g %.*g",
            g_width( value.v0, CGUTF8StringPrecision),
            value.v0,
            g_width( value.v1, CGUTF8StringPrecision),
            value.v1,
            g_width( value.v2, CGUTF8StringPrecision),
            value.v2,
            g_width( value.v3, CGUTF8StringPrecision),
            value.v3);
   return( s);
}
