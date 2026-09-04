//
//  MullePointHistory.h
//  MulleUIBase
//
//  Copyright (c) 2025 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
#ifndef mulle_point_history_h__
#define mulle_point_history_h__

#include "include.h"


struct MullePointHistoryItem
{
   mulle_absolutetime_t   timestamp;
   CGPoint                point;
};


static inline void   MullePointHistoryItemPrintf( FILE *fp, struct MullePointHistoryItem *item)
{
   fprintf( fp, "{ timestamp=%.9f, point=%.2f,%2.f }\n",
                  item->timestamp, item->point.x, item->point.y);
}


struct MullePointHistory
{
   struct MullePointHistoryItem    items[ 8];
   unsigned int                    i;
};


static inline void   _MullePointHistoryAdd( struct MullePointHistory *p,
                                           mulle_absolutetime_t timestamp,
                                           CGPoint point)
{
   p->i                      = (p->i + 1) & 0x7;
   p->items[ p->i].timestamp = timestamp;
   p->items[ p->i].point     = point;
}

//
// if previous timestamp is closer than xxx, then do what ?
// drop old ? drop new (!) ? interpolate ?
//
static inline void   MullePointHistoryAdd( struct MullePointHistory *p,
                                           mulle_absolutetime_t timestamp,
                                           CGPoint point)
{
   // drop new, if its coming in too quickly
   if( p->items[ p->i].timestamp + 0.01 > timestamp)
      return;
   _MullePointHistoryAdd( p, timestamp, point);
}


static inline void   MullePointHistoryStart( struct MullePointHistory *p,
                                             mulle_absolutetime_t timestamp,
                                             CGPoint point)
{
   unsigned int   n;

   p->i = 0;
   n    = 8;
   do
      _MullePointHistoryAdd( p, timestamp, point);
   while( --n);
}

static inline void   MullePointHistoryPrint( FILE *fp,
                                             struct MullePointHistory *p)
{
#ifdef SCROLLVIEW_DEBUG
   unsigned int   n, i;

   i = p->i;
   n = 8;
   do
   {
      MullePointHistoryItemPrintf( fp, &p->items[ i]);
      i = (i - 1) & 0x7;
   }
   while( --n);
#endif
}


//
// start is the current time - 0.5 (or so) to get values from the past
// returns the position at that time
//
static inline struct MullePointHistoryItem
   MullePointHistoryGetItemForTimestamp( struct MullePointHistory *p,
                                         mulle_absolutetime_t timestamp)
{
   unsigned int                   n;
   struct MullePointHistoryItem   *last;

   last = &p->items[ p->i];
   n    = 8;
   do
   {
      if( p->items[ p->i].timestamp < timestamp)
         break;
      last = &p->items[ p->i];
      p->i = (p->i - 1) & 0x7;
   }
   while( --n);

   return( *last);
}


#endif
