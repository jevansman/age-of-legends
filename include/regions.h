#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);

static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    // TODO: Since there's no current multi-region support, we have this constant for the purposes of regional form comparisons.
    return REGION_SINNOH;
}

// Four Regions: the region comes from the map header (see four_regions.c).
enum Region GetCurrentRegion(void);
// Four Regions: the region a map section (e.g. a met location) belongs to.
enum Region GetMapSecRegion(u32 mapSecId);

#endif // GUARD_REGIONS_H
