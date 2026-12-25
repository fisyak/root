// @(#)root/table:$Id$
// Author: Valery Fine(fine@bnl.gov)   01/03/2001

/*************************************************************************
 * Copyright (C) 1995-2004, Rene Brun and Fons Rademakers.               *
 * Copyright (C) 2001 [BNL] Brookhaven National Laboratory.              *
 * All rights reserved.                                                  *
 *                                                                       *
 * For the licensing terms see $ROOTSYS/LICENSE.                         *
 * For the list of contributors see $ROOTSYS/README/CREDITS.             *
 *************************************************************************/
#include <cstring>
#include <cstddef>
#include "TIndexTable.h"

#include "TTableDescriptor.h"

//////////////////////////////////////////////////////////////////////////////
// TIndexTable class is helper class to keep the list of the referencs to the
// TTable rows and iterate over it.
// TIndexTable is a persistent class.
// The pointer to the TIndexTable object may be used as an element
// of the TTable row and saved with the table all together.
//
// For example, the track table may contain a member to the "map" of the hits
//  struct {
//    float helix;
//    TIndexTable *hits;
//  } tracks_t;
//
//   // Create track table:
//   LArTrackTable *tracks = new LArTrackTable(...);
//
//   // Get pointer to the hit table
//   LArHitTable *hits = GiveMeHits();
//   // Loop over all tracks
//   LArTrackTable::iterator track = tracks->begin();
//   LArTrackTable::iterator last = tracks->end();
//   for (;track != last;track++) {
//     // Find all hits of this track
//      LArHitTable::iterator hit     = hits->begin();
//      LArHitTable::iterator lastHit = hits->end();
//      Long_t hitIndx = 0;
//      // Create an empty list of this track hits
//      (*track).hits = new TIndexTable(hits);
//      for(;hit != lastHit;hit++,hitIndx) {
//        if (IsMyHit(*hit)) {  // add this hit index to the current track
//           (*track).hits->push_back(hitIndx);
//        }
//      }
//   }
//___________________________________________________________________

// TableClassImpl(TIndexTable,int);
   TTableDescriptor *TIndexTable::fgColDescriptors = TIndexTable::CreateDescriptor();
   ClassImp(TIndexTable);

   TableClassStreamerImp(TIndexTable)

////////////////////////////////////////////////////////////////////////////////
///to be documented

TIndexTable::TIndexTable(const TTable *table):TTable("Index",-1), fRefTable(table)
{
   if (!fgColDescriptors)    CreateDescriptor();
   fSize = fgColDescriptors->Sizeof();
   // Add refered table to this index.
   // yf  if (table) Add((TDataSet *)table);
}
////////////////////////////////////////////////////////////////////////////////
///to be documented

TTableDescriptor *TIndexTable::CreateDescriptor()
{
   if (!fgColDescriptors) {
      // Set an empty descriptor
      fgColDescriptors= new TTableDescriptor("int");
      // Create one
      if (fgColDescriptors) {
         TTableDescriptor  &dsc = *fgColDescriptors;
         tableDescriptor_st row;

         memset(&row,0,sizeof(row));
	 auto copy_str = [](char* dst, const char* src, std::size_t size) -> std::size_t {
	   const std::size_t len = std::strlen(src);
	   if (size > 0) {
	     const std::size_t n = (len >= size) ? size - 1 : len;
	     std::memcpy(dst, src, n);
	     dst[n] = '\0';
	   }
	   return len;
	 };
         copy_str(row.fColumnName,"index",sizeof(row.fColumnName));// strlcpy(row.fColumnName,"index",sizeof(row.fColumnName));

         row.fType = kInt;
         row.fTypeSize = sizeof(Int_t);
         row.fSize = row.fTypeSize;
         dsc.AddAt(&row);
      }
   }
   return fgColDescriptors;
}

////////////////////////////////////////////////////////////////////////////////
///return column descriptor

TTableDescriptor *TIndexTable::GetDescriptorPointer() const
{
   return fgColDescriptors;
}

////////////////////////////////////////////////////////////////////////////////
///set table descriptor

void TIndexTable::SetDescriptorPointer(TTableDescriptor *list)
{
   fgColDescriptors = list;
}

//___________________________________________________________________

////////////////////////////////////////////////////////////////////////////////
///to be documented

const TTable *TIndexTable::Table() const
{
   return fRefTable;
}
