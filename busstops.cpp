/*busstops.cpp*/

//
// A collection of busstops in the Open Street Map.
// 
// Stephi Lyou
// Northwestern University
// CS 211
// 

#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <vector>
#include <map>
#include <utility>
#include "busstops.h"
#include "busstop.h"
#include "building.h"
#include "nodes.h"
#include "dist.h"

using namespace std;

//
// readMapBusstops
//
// Given an XML document, reads through the document and 
// stores all the busstops into the given vector.
//
void BusStops::readMapBusstops(string& filename)
{
   string line;
   ifstream input;
   input.open(filename);
   
   while (!input.eof())
   {
      getline(input, line);  // read a line from the input file

      if (input.fail())
         break;

      stringstream parser(line);  // setup to parse the line

      string stopID, busRoute, stopName, direction, location, lat, lon;

      getline(parser, stopID, ',');
      getline(parser, busRoute, ',');
      getline(parser, stopName, ',');
      getline(parser, direction, ',');
      getline(parser, location, ',');
      getline(parser, lat, ',');
      getline(parser, lon);
   
      this->MapBusstops.push_back(BusStop(stoi(stopID), stoi(busRoute), stopName, direction, location, stod(lat), stod(lon)));
   }
}


// 
// sortByID
//
// comparison function that sorts a list of buses by their stopID
bool BusStops::sortByID(const BusStop& a, const BusStop& b)
{
  return a.StopID < b.StopID;
}

//
// print
//
// prints each bustop to the console.
//
void BusStops::print()
{
  // sorts the MapBusstops first, then for every busstop in the map, print it out
  sort(this->MapBusstops.begin(), this->MapBusstops.end(), sortByID);
  for (BusStop& B : this->MapBusstops) {
    B.print();
  }
}


//
// getNumMapBusstops
//
// gets the number of busstops
int BusStops::getNumMapBusstops() {
  return (int) this->MapBusstops.size();
}

//
// compare
//
// another comparison function to sort by distance 
bool BusStops::compare(const pair<BusStop, double>& a, const pair<BusStop, double>& b)
{
  return a.second < b.second;
}


//
// closestStop
//
// find the closest southbound and northbound stop
void BusStops::closestStop(Building& building, Nodes& nodes, CURL* curl)
{
  // initializing variables
  double building_lat = building.getLocation(nodes).first;
  double building_lon = building.getLocation(nodes).second;
  vector<pair <BusStop, double>> DistAndID;
  BusStop southbound(0,0,"false", "false", "false", 0.0, 0.0);
  BusStop northbound(0,0,"false", "false", "false", 0.0, 0.0);
  double south_dist;
  double north_dist;

  // for every busstop in the MapBusstops, get the distance from the building to the busstop and store it in the vector
  for (BusStop B : this->MapBusstops)
  {
    double dist = distBetween2Points(building_lat, building_lon, B.Lat, B.Lon);
    DistAndID.push_back(make_pair(B, dist));
  }

  // sort the vector by distance
  sort(DistAndID.begin(), DistAndID.end(), compare);

  // for every item in the vector, get the first southbound busstop
  for (size_t i = 0; i < DistAndID.size(); i++)
  {
    if (DistAndID[i].first.Direction == "Southbound") {
      southbound = DistAndID[i].first;
      south_dist = DistAndID[i].second;
      break;
    }
  }

  // for every item in the vector, get the first northbound busstop
  for (size_t i = 0; i < DistAndID.size(); i++)
  {
    if (DistAndID[i].first.Direction == "Northbound") {
      northbound = DistAndID[i].first;
      north_dist = DistAndID[i].second;
      break;
    }
  }

  // print out the information
  cout << "Closest southbound bus stop:" << endl;
  cout << "  " << southbound.StopID << ": " << southbound.StopName << ", bus #" << southbound.BusRoute << ", " << southbound.Location << ", " << south_dist << " miles" << endl;
  southbound.getPredictions(curl);
  cout << "Closest northbound bus stop:" << endl;
  cout << "  " << northbound.StopID << ": " << northbound.StopName << ", bus #" << northbound.BusRoute << ", " << northbound.Location << ", " << north_dist << " miles" << endl;
  northbound.getPredictions(curl);
}
