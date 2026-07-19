/*busstops.h*/

//
// A collection of busstops in the Open Street Map.
// 
// Stephi Lyou
// Northwestern University
// CS 211
// 

#pragma once
#include <vector>
#include <string>
#include <utility>
#include "busstop.h"
#include "building.h"
#include "nodes.h"
using namespace std;

class BusStops
{
public:
    vector<BusStop> MapBusstops;

    //
    // readMapBusstops
    //
    // Given an XML document, reads through the document and 
    // stores all the busstops into the given vector.
    //
    void readMapBusstops(string& filename);

    //
    // print
    //
    // prints each busstop to the console.
    //
    void print();

    //
    // sortByID
    //
    // given two busstops, sort by stopID
    static bool sortByID(const BusStop& a, const BusStop& b);

    //
    // getNumMapBusstops
    //
    // returns the number of busttops
    int getNumMapBusstops();

    //
    // closestStop
    //
    // finds and prints out the closest stop to a building
    void closestStop(Building& building, Nodes& nodes, CURL* curl);

    //
    // compare
    //
    // given two items, sort by distance
    static bool compare(const pair<BusStop, double>& a, const pair<BusStop, double>& b);
};