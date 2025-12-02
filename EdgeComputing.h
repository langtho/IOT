#ifndef EDGECOMPUTE_H
#define EDGECOMPUTE_H

#include <math.h>
#include "MakeJSON.h" // Needed to access the esp_model structure

// Radius in Kilometers for Hotspot calculation
// Per TP: "Un objet/piscine est un hotspot si la valeur de sa température est supérieure à celles de tous les autres objets dans un rayon de 10 Kms."
#define HOTSPOT_RADIUS_KM 10.0 

// Haversine Formula to calculate distance in km between two GPS points
// Reference: https://en.wikipedia.org/wiki/Haversine_formula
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

// Verifie si un voisin est plus chaud que nous
bool checkNeighbor(esp_model *me, double neighborLat, double neighborLon, float neighborTemp) {
    double dist = calculateDistance(me->latitude, me->longitude, neighborLat, neighborLon);

    if (dist <= HOTSPOT_RADIUS_KM && neighborTemp > me->temperature) {
        return true; 
    }
    return false; 
}

#endif