// Christmas easter egg: on Christmas Eve, Santa's sleigh flies over every home at
// local midnight and shows up in the flight tracker as a rare aircraft.
// Pure C++ (no Arduino), unit-tested on the host.
#pragma once

#include <cstdint>

#include "aircraft.h"

namespace santa {

constexpr const char* kType = "SLEI";      // type designator in data/aircraft_types.csv
constexpr const char* kCallsign = "SANTA1";
constexpr const char* kHex = "5a4e7a";     // not a real ICAO address range in use
constexpr int64_t kVisitHalfS = 10 * 60;   // overhead within +/- 10 minutes of midnight

// Local (solar) midnight at the end of December 24 for a home at `lonDeg`, in the year of `now`.
int64_t midnightOverhead(int64_t now, double lonDeg);

// Fills `out` with Santa's sleigh if it is near the home at `now`: it comes in from the
// east, passes overhead at midnight and leaves to the west, crossing `rangeKm` either side.
// Returns false outside the visit.
bool sleigh(int64_t now, double homeLat, double homeLon, float rangeKm, ac::Aircraft& out);

// Gregorian year of a unix time (UTC).
int yearOf(int64_t t);

// ---- Christmas Eve tracker (shown before the visit, from late afternoon on December 24)

// Local clock hour on December 24 when the tracker starts.
constexpr int kTrackerStartHour = 16;

// Santa leaves the North Pole when it is midnight on the date line (12:00 UTC on December 24)
// and then follows local midnight westwards around the world.
int64_t departure(int64_t now);

// True from kTrackerStartHour (local clock, `tzOffsetS` from UTC) on December 24 until his
// visit to the home at `homeLon` begins.
bool trackerActive(int64_t now, double homeLon, int tzOffsetS);

// Where Santa is at `now` on his way to the home. `atPole` is set (and the position is the
// North Pole) before he has left. His path weaves north and south, settling onto the home's
// latitude as he gets close.
void position(int64_t now, double homeLat, double homeLon, double& lat, double& lon, bool& atPole);

// Latitude of his path at longitude `lon`, on the way to the home.
double pathLat(double lon, double homeLat, double homeLon);

// Ground speed (km/h) of a sleigh keeping pace with midnight at latitude `lat`.
double speedKmh(double lat);

// A cheerful running total: share of the world's presents delivered so far (0..1), by how
// far round the world he has travelled.
double deliveredFraction(int64_t now);

}  // namespace santa
