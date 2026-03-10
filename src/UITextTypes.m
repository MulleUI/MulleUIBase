#import "UITextTypes.h"

#import "import-private.h"


NS_ENUM_TABLE( UITextAlignment, 3) =
{
   NS_ENUM_ITEM( UITextAlignmentLeft),
   NS_ENUM_ITEM( UITextAlignmentRight),
   NS_ENUM_ITEM( UITextAlignmentCenter)
};


NS_ENUM_TABLE( UITextVerticalAlignment, 5) =
{
   NS_ENUM_ITEM( UITextAlignmentBaseline),
   NS_ENUM_ITEM( UITextAlignmentTop),
   NS_ENUM_ITEM( UITextAlignmentBottom),
   NS_ENUM_ITEM( UITextAlignmentMiddle),
   NS_ENUM_ITEM( UITextAlignmentFill)
};


NS_ENUM_TABLE( NSLineBreakMode, 2) =
{
   NS_ENUM_ITEM( NSLineBreakByClipping),
   NS_ENUM_ITEM( NSLineBreakByWordWrapping)
};
