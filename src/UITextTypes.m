#import "UITextTypes.h"

#import "import-private.h"


NS_ENUM_TABLE( CATextLayerAlignmentMode, 3) =
{
   NS_ENUM_ITEM( CAAlignmentLeft),
   NS_ENUM_ITEM( CAAlignmentRight),
   NS_ENUM_ITEM( CAAlignmentCenter)
};


NS_ENUM_TABLE( CATextLayerVerticalAlignmentMode, 6) =
{
   NS_ENUM_ITEM( MulleTextVerticalAlignmentMiddle),
   NS_ENUM_ITEM( MulleTextVerticalAlignmentBaseline),
   NS_ENUM_ITEM( MulleTextVerticalAlignmentBoundsMiddle),
   NS_ENUM_ITEM( MulleTextVerticalAlignmentVisualMiddle),
   NS_ENUM_ITEM( MulleTextVerticalAlignmentTop),
   NS_ENUM_ITEM( MulleTextVerticalAlignmentBottom)
};


NS_ENUM_TABLE( NSLineBreakMode, 2) =
{
   NS_ENUM_ITEM( NSLineBreakByClipping),
   NS_ENUM_ITEM( NSLineBreakByWordWrapping)
};
