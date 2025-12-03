#ifndef EDGECOMPUTE_H
#define EDGECOMPUTE_H

#include <math.h>
#include "MakeJSON.h"

// Radius in Kilometers for Hotspot calculation
#define HOTSPOT_RADIUS_KM 10.0 

// Haversine Formula to calculate distance in km between two GPS points
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth radius in km
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    
    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = pow(sin(dLat / 2), 2) + pow(sin(dLon / 2), 2) * cos(lat1) * cos(lat2);
    double c = 2 * asin(sqrt(a));
    return R * c;
}

// Verification if Neighbor is hotter
bool checkNeighbor(esp_model *me, double neighborLat, double neighborLon, float neighborTemp) {
    double dist = calculateDistance(me->latitude, me->longitude, neighborLat, neighborLon);

    if (dist <= HOTSPOT_RADIUS_KM && neighborTemp > me->temperature) {
        return true; 
    }
    return false; 
}

#endif