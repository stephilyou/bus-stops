/*building.cpp*/

//
// A building in the Open Street Map.
// 
// Stephi Lyou
// Northwestern University
// CS 211
// 

#include <iostream>
#include <utility>

#include "building.h"

using namespace std;


//
// constructor
//
Building::Building(long long id, string name, string streetAddr)
  : ID(id), Name(name), StreetAddress(streetAddr)
{
  //
  // the proper technique is to use member initialization list above,
  // in the same order as the data members are declared:
  //
  //this->ID = id;
  //this->Name = name;
  //this->StreetAddress = streetAddr;

  // vector is default initialized by its constructor
}

//
// print
// 
// prints information about a building --- id, name, etc. -- to
// the console. The function is passed the Nodes for searching 
// purposes.
//
void Building::print(Nodes& nodes)
{
  cout << this->Name << endl;
  cout << "Address: " << this->StreetAddress << endl;
  cout << "Building ID: " << this->ID << endl;

  int count = 0;

  // for every node in the NodeIDs, find the node and count the number of nodes
  for (long long nodeid : this->NodeIDs)
  {
    double lat = 0.0;
    double lon = 0.0;
    bool entrance = false;

    bool found = nodes.find(nodeid, lat, lon, entrance);

    if (found) {
      count++;
    }
    else {
      cout << "**NOT FOUND**" << endl;
    }
  }//for
  cout << "# perimeter nodes: " << count << endl;
  cout << "Location: (" << this->getLocation(nodes).first << ", " << this->getLocation(nodes).second << ")" << endl;
}

//
// adds the given nodeid to the end of the vector.
//
void Building::add(long long nodeid)
{
  this->NodeIDs.push_back(nodeid);
}

//
// gets the center (lat, lon) of the building based on the nodes that form the perimeter
//
pair<double, double> Building::getLocation(const Nodes& nodes)
{
  // initializing variables
  double total_lat = 0.0;
  double total_lon = 0.0;
  double lat = 0.0;
  double lon = 0.0;
  bool entrance = false;
  int count = 0;

  // for every node in the NodeIDs, add the lat and lon to their respective variables
  for (long long nodeid : this->NodeIDs) 
  {
    bool found = nodes.find(nodeid, lat, lon, entrance);
    if (found)
    {
      total_lat = total_lat + lat;
      total_lon = total_lon + lon;
      count++;
    }
  }

  // calculate the average 
  double avgLat = total_lat / count;
  double avgLon = total_lon / count;
  return make_pair(avgLat, avgLon);
}
