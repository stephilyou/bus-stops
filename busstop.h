/*busstop.h*/

//
// A busstop in the Open Street Map.
// 
// Stephi Lyou
// Northwestern University
// CS 211
//

#pragma once
#include "curl_util.h"
#include <string>
using namespace std;

class BusStop
{
public:
    int StopID;
    int BusRoute;
    string StopName;
    string Direction;
    string Location;
    double Lat;
    double Lon;

    //
    // constructor
    //
    BusStop(int stopID, int busRoute, string stopName, string direction, string location, double lat, double lon);

    //
    // getPredictions
    //
    // get the bus stop predictions
    void getPredictions(CURL* curl);

    //
    // print
    //
    // prints out the information of a bus stop
    void print();
};
