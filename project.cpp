#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

#define yellow "\033[1;33m"
#define cyan "\033[0;36m"
#define red "\033[1;31m"
#define green "\033[1;32m"
#define magenta "\033[0;35m"
#define pink "\033[1;35m"
#define purple "\033[2;35m"
#define reset "\033[0m"

int hashFunction(char ch)
{
    return ch - 'A';
}

class Vehicle
{
    string v_Id;
    char route_start;
    char route_end;
    string priority;
    string path;
    Vehicle* next;

public:
    Vehicle(string id, char st, char en, string p, Vehicle* n) : v_Id(id), route_start(st), route_end(en), priority(p), next(n), path("") {}

    string getVId() { return v_Id; }
    char getRouteStart() { return route_start; }
    char getRouteEnd() { return route_end; }
    string getPriority() { return priority; }
    string getPath() { return path; }
    Vehicle* getNext() { return next; }
    void setVId(string id) { v_Id = id; }
    void setRouteStart(char st) { route_start = st; }
    void setRouteEnd(char en) { route_end = en; }
    void setPriority(string p) { priority = p; }
    void setNext(Vehicle* n) { next = n; }
    void setpath(string p) { path = p; }
};

class Edge
{
    char vertex_Id;
    int travel_time;
    bool is_blocked;
    Edge* next;
    int congestion;

public:
    Edge(char id, int tt, bool ib, Edge* n) : vertex_Id(id), travel_time(tt), is_blocked(ib), next(n), congestion(0) {}

    char getVertexId() { return vertex_Id; }
    int getTravelTime() { return travel_time; }
    bool getIsBlocked() { return is_blocked; }
    Edge* getNext() { return next; }
    int getCongestion() { return congestion; }
    void setVertexId(char id) { vertex_Id = id; }
    void setTravelTime(int tt) { travel_time = tt; }
    void setIsBlocked(bool ib) { is_blocked = ib; }
    void setNext(Edge* n) { next = n; }
    void setCongestion(int c) { congestion = c; }
};

class Vertex
{
    char vertex_Id;
    Edge* connected_Vertex;
    int green_time;

public:
    Vertex() : vertex_Id(' '), connected_Vertex(nullptr), green_time(-1) {}
    Vertex(char id, int gt, Edge* n) : vertex_Id(id), green_time(gt), connected_Vertex(n) {}
    ~Vertex()
    {
        Edge* temp = connected_Vertex;
        while (temp != nullptr)
        {
            Edge* t = temp;
            temp = temp->getNext();
            delete t;
        }
    }

    char getVertexId() { return vertex_Id; }
    Edge* getConnectedVertex() { return connected_Vertex; }
    int getGreenTime() { return green_time; }
    void setVertexId(char id) { vertex_Id = id; }
    void setConnectedVertex(Edge* n) { connected_Vertex = n; }
    void setGreenTime(int gt) { green_time = gt; }

    void addEdge(char vertex_id, int travel_time)
    {
        Edge* temp = connected_Vertex;
        Edge* prev = nullptr;

        while (temp != nullptr)
        {
            if (temp->getVertexId() == vertex_id)
            {
                temp->setTravelTime(travel_time);
                return;
            }
            prev = temp;
            temp = temp->getNext();
        }

        Edge* newEdge = new Edge(vertex_id, travel_time, false, nullptr);
        if (prev != nullptr)
        {
            prev->setNext(newEdge);
        }
        else
        {
            connected_Vertex = newEdge;
        }
    }

    void markEdgeBlocked(char vertex_id)
    {
        if (connected_Vertex == nullptr)
        {
            return;
        }
        else
        {
            Edge* temp = connected_Vertex;
            while (temp != nullptr)
            {
                if (temp->getVertexId() == vertex_id)
                {
                    temp->setIsBlocked(true);
                    return;
                }
                temp = temp->getNext();
            }
        }
    }
};

class Traffic_System
{
    Vertex adjacency_list[26];
    Vehicle* vehicle_List;

    void recursiveDFS(char at, char destination, char paths[], bool visited[], int pathIdx)
    {

        int currVerticeIdx = hashFunction(at);

        // keeping track of the visited vertex
        visited[currVerticeIdx] = true;

        // adding the vertice in the queue
        paths[pathIdx++] = at;

        // if we reach the destination, we will print the path using the queue
        if (at == destination)
        {
            for (int i = 0; i < pathIdx; i++)
            {
                cout << magenta << paths[i] << pink;
                if (i != pathIdx - 1)
                {
                    cout << " -> ";
                }
            }
            cout << endl;
        }
        else
        {
            // now we get the adjacency list of the current vertex
            Edge* currEdge = adjacency_list[currVerticeIdx].getConnectedVertex();

            while (currEdge)
            {
                char edgeVertex = currEdge->getVertexId();
                if (!visited[hashFunction(edgeVertex)] && !currEdge->getIsBlocked())
                {
                    recursiveDFS(edgeVertex, destination, paths, visited, pathIdx);
                }
                currEdge = currEdge->getNext();
            }
        }

        // for backtracking removing the current vertex from the queue
        visited[currVerticeIdx] = false;
        pathIdx--;
    }

public:
    Traffic_System()
    {
        vehicle_List = nullptr;

        for (int i = 0; i < 26; i++)
        {
            adjacency_list[i] = Vertex();
        }
    }

    Vehicle* getVehicleList()
    {
        return vehicle_List;
    }

    void initAdjacencyList()
    {
        ifstream file("road_network.csv");

        if (!file.is_open())
        {
            cout << "Error: Could not open file " << "road_network.csv" << endl;
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            char vertex_id;
            char edge_vertex_id;
            int travelTime;

            string word;
            stringstream ss(line);
            int counter = 0;

            while (getline(ss, word, ','))
            {
                if (counter == 0)
                {
                    vertex_id = word[0];
                    counter++;
                }
                else if (counter == 1)
                {
                    edge_vertex_id = word[0];
                    counter++;
                }
                else if (counter == 2)
                {
                    travelTime = stoi(word);
                    int index = hashFunction(vertex_id);
                    if (adjacency_list[index].getVertexId() == ' ')
                    {
                        adjacency_list[index].setVertexId(vertex_id);
                    }
                    adjacency_list[index].addEdge(edge_vertex_id, travelTime);
                    counter = 0;
                }
            }
        }

        file.close();
    }

    void setRoadClosures()
    {
        ifstream file("road_closures.csv");

        if (!file.is_open())
        {
            cout << "Error: Could not open file " << "road_closures.csv" << endl;
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            char vertex_id;
            char edge_vertex_id;
            string Status;

            string word;
            stringstream ss(line);
            int counter = 0;

            while (getline(ss, word, ','))
            {
                if (counter == 0)
                {
                    vertex_id = word[0];
                    counter++;
                }
                else if (counter == 1)
                {
                    edge_vertex_id = word[0];
                    counter++;
                }
                else if (counter == 2)
                {
                    Status = word;
                    if (Status == "Blocked" || Status == "Under Repair")
                    {
                        int index = hashFunction(vertex_id);
                        adjacency_list[index].markEdgeBlocked(edge_vertex_id);
                    }
                    counter = 0;
                }
            }
        }

        file.close();
    }

    void setSignalTime()
    {
        ifstream file("traffic_signals.csv");

        if (!file.is_open())
        {
            cout << "Error: Could not open file " << "traffic_signals.csv" << endl;
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            char vertex_id;
            int time;

            string word;
            stringstream ss(line);
            int counter = 0;

            while (getline(ss, word, ','))
            {
                if (counter == 0)
                {
                    vertex_id = word[0];
                    counter++;
                }
                else if (counter == 1)
                {
                    time = stoi(word);
                    int index = hashFunction(vertex_id);
                    adjacency_list[index].setGreenTime(time);
                    if (adjacency_list[index].getVertexId() == ' ')
                    {
                        continue;
                    }
                    counter = 0;
                }
            }
        }

        file.close();
    }

    void setVehiclesList()
    {
        ifstream file("vehicles.csv");

        if (!file.is_open())
        {
            cout << "Error: Could not open file " << "vehicles.csv" << endl;
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            char st_vertex;
            char en_vertex;
            string vehicle_id;

            string word;
            stringstream ss(line);
            int counter = 0;

            while (getline(ss, word, ','))
            {
                if (counter == 0)
                {
                    vehicle_id = word;
                    counter++;
                }
                else if (counter == 1)
                {
                    st_vertex = word[0];
                    counter++;
                }
                else if (counter == 2)
                {
                    en_vertex = word[0];
                    if (vehicle_List == nullptr)
                    {
                        vehicle_List = new Vehicle(vehicle_id, st_vertex, en_vertex, "normal", nullptr);
                    }
                    else
                    {
                        Vehicle* temp = vehicle_List;
                        while (temp->getNext() != nullptr)
                        {
                            temp = temp->getNext();
                        }
                        temp->setNext(new Vehicle(vehicle_id, st_vertex, en_vertex, "normal", nullptr));
                    }
                    counter = 0;
                }
            }
        }

        file.close();
    }

    void setEmergencyVehicle()
    {
        ifstream file("emergency_vehicles.csv");

        if (!file.is_open())
        {
            cout << "Error: Could not open file " << "emergency_vehicles.csv" << endl;
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            char st_vertex;
            char en_vertex;
            string vehicle_id;
            string priority;

            string word;
            stringstream ss(line);
            int counter = 0;

            while (getline(ss, word, ','))
            {
                if (counter == 0)
                {
                    vehicle_id = word;
                    counter++;
                }
                else if (counter == 1)
                {
                    st_vertex = word[0];
                    counter++;
                }
                else if (counter == 2)
                {
                    en_vertex = word[0];
                    counter++;
                }
                else if (counter == 3)
                {
                    priority = word;
                    if (vehicle_List == nullptr)
                    {
                        vehicle_List = new Vehicle(vehicle_id, st_vertex, en_vertex, priority, nullptr);
                    }
                    else
                    {
                        if (priority == "High")
                        {
                            Vehicle* newVehicle = new Vehicle(vehicle_id, st_vertex, en_vertex, priority, nullptr);
                            newVehicle->setNext(vehicle_List);
                            vehicle_List = newVehicle;
                        }
                        else
                        {
                            Vehicle* temp = vehicle_List;
                            while (temp->getNext() != nullptr)
                            {
                                temp = temp->getNext();
                            }
                            temp->setNext(new Vehicle(vehicle_id, st_vertex, en_vertex, priority, nullptr));
                        }
                    }
                    counter = 0;
                }
            }
        }

        file.close();
    }
    void displayTrafficNetwrok()
    {
        for (int i = 0; i < 26; i++)
        {
            if (adjacency_list[i].getVertexId() == ' ')
            {
                continue;
            }

            cout << pink << adjacency_list[i].getVertexId() << "-" << reset;
            Edge* edge = adjacency_list[i].getConnectedVertex();
            while (edge)
            {
                cout << magenta << "->" << pink << "(" << edge->getVertexId() << "," << setw(2) << edge->getTravelTime() << ")" << reset;
                edge = edge->getNext();
            }
            cout << "\n";
        }
    }

    void displayVehicles()
    {
        cout << "Emergency Vehicles List:\n";
        Vehicle* temp = vehicle_List;
        while (temp)
        {
            cout << "Vehicle ID: " << temp->getVId()
                << ", Start: " << temp->getRouteStart()
                << ", End: " << temp->getRouteEnd()
                << ", Priority: " << temp->getPriority() << "\n";
            temp = temp->getNext();
        }
    }

    void displaySignalTime()
    {
        for (int i = 0; i < 26; i++)
        {
            if (adjacency_list[i].getVertexId() == ' ')
            {
                continue;
            }

            string color = "";
            
			//set green, yellow, red color according to the green time
			if (adjacency_list[i].getGreenTime() <= 10)
			{
				color = red;
			}
			else if (adjacency_list[i].getGreenTime() <= 30)
			{
				color = yellow;
			}
			else
			{
				color = green;
			}

            cout << pink << "Intersection " << magenta << adjacency_list[i].getVertexId() << pink << " Green Time: " << color << setw(2) << adjacency_list[i].getGreenTime() << " |||||||||||||||||||" << endl << reset;
        }
    }

    void displayBlockedRaod()
    {
        for (int i = 0; i < 26; i++)
        {
            if (adjacency_list[i].getVertexId() == ' ')
            {
                continue;
            }

            Edge* edge = adjacency_list[i].getConnectedVertex();
            while (edge)
            {
                if (edge->getIsBlocked())
                {
                    cout << red << "||||||||||||||" << pink << "Road " << magenta << adjacency_list[i].getVertexId() << pink << " -> " << magenta << edge->getVertexId() << pink << " is Blocked" << red << "|||||||||||||" << reset << endl;
                }
                edge = edge->getNext();
            }
        }
    }

    string dijkstra(char source, char destination)
    {
        int dist[26];
        char prev[26];
        bool visited[26] = { false };

        for (int i = 0; i < 26; i++)
        {
            dist[i] = INT_MAX;
            prev[i] = '\0';
        }

        dist[hashFunction(source)] = 0;

        for (int i = 0; i < 26; i++)
        {
            int u = -1;
            for (int j = 0; j < 26; j++)
            {
                if (!visited[j] && (u == -1 || dist[j] < dist[u]))
                {
                    u = j;
                }
            }

            if (u == -1 || dist[u] == INT_MAX)
            {
                break;
            }

            visited[u] = true;
            if (adjacency_list[u].getVertexId() == destination)
            {
                break;
            }

            Edge* edge = adjacency_list[u].getConnectedVertex();
            while (edge != nullptr)
            {
                if (!edge->getIsBlocked())
                {
                    int v = hashFunction(edge->getVertexId());
                    int travelTime = edge->getTravelTime();
                    int greenTime = adjacency_list[v].getGreenTime();
                    int congestion = edge->getCongestion();
                    int weight = travelTime + ((congestion == -1 ? 0 : congestion) * 4) + (greenTime != 0 ? 200 / greenTime : 200);

                    if (dist[u] + weight < dist[v])
                    {
                        dist[v] = dist[u] + weight;
                        prev[v] = adjacency_list[u].getVertexId();
                    }
                }
                edge = edge->getNext();
            }
        }

        if (dist[hashFunction(destination)] == INT_MAX)
        {
            return "No path found.";
        }
        else
        {
            string result;
            char path[26];
            int path_index = 0;

            for (char at = destination; at != '\0'; at = prev[hashFunction(at)])
            {
                path[path_index++] = at;
            }

            for (int i = path_index - 1; i >= 0; i--)
            {
                result += path[i];
                if (i > 0)
                {
                    result += " ";
                }
            }

            return result;
        }
    }

    string aStar(char source, char destination)
    {
        int dist[26];  // Distance array
        char prev[26]; // Previous node array for reconstructing the path
        bool visited[26] = { false };
        int heuristic[26] = { 0 }; // Placeholder for heuristic values (e.g., straight-line distance)

        // Priority queue using simple arrays
        int pqVertices[26];   // Array for vertices in the priority queue
        int pqPriorities[26]; // Array for priorities in the priority queue
        int pqSize = 0;       // Priority queue size

        // Initialize distance and previous arrays
        for (int i = 0; i < 26; i++)
        {
            dist[i] = INT_MAX;
            prev[i] = '\0';
        }

        int startIndex = hashFunction(source);
        dist[startIndex] = 0;
        pqVertices[pqSize] = startIndex;
        pqPriorities[pqSize] = 0;
        pqSize++;

        // Helper function to pop the vertex with the smallest priority
        auto popMin = [&]() -> int
            {
                if (pqSize == 0)
                    return -1;

                // Find the minimum priority vertex
                int minIndex = 0;
                for (int i = 1; i < pqSize; i++)
                {
                    if (pqPriorities[i] < pqPriorities[minIndex])
                    {
                        minIndex = i;
                    }
                }

                // Remove the vertex and shift the remaining items
                int minVertex = pqVertices[minIndex];
                for (int i = minIndex + 1; i < pqSize; i++)
                {
                    pqVertices[i - 1] = pqVertices[i];
                    pqPriorities[i - 1] = pqPriorities[i];
                }
                pqSize--;
                return minVertex;
            };

        // Main loop
        while (pqSize > 0)
        {
            int u = popMin();

            if (visited[u])
                continue;
            visited[u] = true;

            // If the destination is reached, break
            if (adjacency_list[u].getVertexId() == destination)
            {
                break;
            }

            Edge* edge = adjacency_list[u].getConnectedVertex();
            while (edge != nullptr)
            {
                if (!edge->getIsBlocked())
                {
                    int v = hashFunction(edge->getVertexId());
                    int travelTime = edge->getTravelTime();
                    int greenTime = adjacency_list[v].getGreenTime();
                    int congestion = edge->getCongestion();
                    int weight = travelTime + ((congestion == -1 ? 0 : congestion) * 4) + (greenTime != 0 ? 200 / greenTime : 200);

                    int tentativeDist = dist[u] + weight;

                    // Heuristic function (can be customized for your use case)
                    int h = 0; // Replace with your heuristic value calculation
                    int f = tentativeDist + h;

                    if (tentativeDist < dist[v])
                    {
                        dist[v] = tentativeDist;
                        prev[v] = adjacency_list[u].getVertexId();

                        // Add to priority queue
                        pqVertices[pqSize] = v;
                        pqPriorities[pqSize] = f;
                        pqSize++;
                    }
                }
                edge = edge->getNext();
            }
        }

        // Reconstruct the path
        if (dist[hashFunction(destination)] == INT_MAX)
        {
            return "No path found.";
        }
        else
        {
            string result;
            char path[26];
            int path_index = 0;

            for (char at = destination; at != '\0'; at = prev[hashFunction(at)])
            {
                path[path_index++] = at;
            }

            for (int i = path_index - 1; i >= 0; i--)
            {
                result += path[i];
                if (i > 0)
                {
                    result += " ";
                }
            }

            return result;
        }
    }

    void setVehiclesPath()
    {
        Vehicle* temp = vehicle_List;
        while (temp != nullptr)
        {

            if (temp->getPath() == "")
            {
                temp->setpath(dijkstra(temp->getRouteStart(), temp->getRouteEnd()));
            }
            else
            {
                temp->setpath(dijkstra(temp->getPath()[0], temp->getRouteEnd()));
            }

            temp = temp->getNext();
        }
    }

    void setConjestions()
    {
        Vehicle* temp = vehicle_List;
        while (temp != nullptr)
        {
            string path = temp->getPath();

            if (path != "No path found.")
            {
                char st_vertex = path[0];
                char en_vertex = path[2];

                int index = hashFunction(st_vertex);
                Edge* edge = adjacency_list[index].getConnectedVertex();

                while (edge != nullptr)
                {
                    if (edge->getVertexId() == en_vertex)
                    {
                        edge->setCongestion(edge->getCongestion() + 1);
                        break;
                    }
                    edge = edge->getNext();
                }
            }

            temp = temp->getNext();
        }
        changeGreenTime();
    }

    void changeGreenTime()
    {
        for (int i = 0; i < 26; i++)
        {
            Vertex& temp = adjacency_list[i];
            int no_cars = 0;

            for (int t = 0; t < 26; t++)
            {
                if (t == i)
                {
                    continue;
                }

                Edge* edge = adjacency_list[t].getConnectedVertex();
                while (edge != nullptr)
                {
                    if (edge->getVertexId() == temp.getVertexId())
                    {
                        no_cars += edge->getCongestion();
                        break;
                    }
                    edge = edge->getNext();
                }
            }

            if (no_cars != 0)
            {
                temp.setGreenTime(temp.getGreenTime() + no_cars * 2);
            }
            else
            {
                temp.setGreenTime(5);
            }
        }
    }

    void addEdge(char st_vertex, char en_vertex, int tt)
    {
        int index = hashFunction(st_vertex);
        if (adjacency_list[index].getVertexId() != ' ')
        {
            adjacency_list[index].addEdge(en_vertex, tt);
        }
        setConjestions();
    }

    void displayConjestion()
    {
        for (int i = 0; i < 26; i++)
        {
            Edge* edge = adjacency_list[i].getConnectedVertex();
            while (edge)
            {
				string color = "";
				if (edge->getCongestion() >= 5)
				{
					color = red;
				}
				else if (edge->getCongestion() >= 3)
				{
					color = yellow;
				}
				else
				{
					color = green;
				}

                cout << pink << "Road " << magenta << adjacency_list[i].getVertexId() << pink << " -> " << magenta << edge->getVertexId() << pink << " Vehicles: " << color << edge->getCongestion() << " |||||||||||||||||||||||||" << endl;
                edge = edge->getNext();
            }
        }
    }

    void markRoadBlocked(char st, char en)
    {
        int index = hashFunction(st);
        if (adjacency_list[index].getVertexId() != ' ')
        {
            Edge* edge = adjacency_list[index].getConnectedVertex();
            while (edge != nullptr)
            {
                if (edge->getVertexId() == en)
                {
                    if (edge->getIsBlocked())
                    {
                        edge->setIsBlocked(false);
						cout << green << "|||||||||||| " << "Road " << magenta << st << pink << " -> " << magenta << en << green << " is now Open" << " ||||||||||||" << reset << endl;
                    }
                    else
                    {
                        edge->setIsBlocked(true);
						cout << red << "|||||||||| " << "Road " << magenta << st << pink << " -> " << magenta << en << red << " is now Blocked" << " |||||||||||" << reset << endl;
                    }
                    break;
                }
                edge = edge->getNext();
            }
        }
        setVehiclesPath();
    }

    void stimulateMovement()
    {
        Vehicle* temp = vehicle_List;
        while (temp != nullptr)
        {
            // extracting the current path and checking if it is empty
            string path = temp->getPath();

            if (path == "No path found.")
            {
                temp = temp->getNext();
                continue;
            }
            
            cout << yellow << "+          ---------------------------          +" << reset << endl;

            if (path.length() == 1)
            {
                cout << pink << "Vehicle " << magenta << setw(4) << temp->getVId() << green << " Destination Already Reached" << endl;
				temp = temp->getNext();

				continue;
            }
            
            // grabbing the required vertices
            char current_vertex = path[0];
            char next_vertex = path[2];

            // printing the current path knowing that it is not empty
			cout << pink << "Vehicle " << magenta << setw(4) << temp->getVId() << pink << " Current Path: " << reset;
			for (int i = 0; i < path.length(); i += 2)
			{
				cout << magenta << path[i] << pink;
				if (i != path.length() - 1)
				{
					cout << "->";
				}
			}
            cout << endl;

            // at least 3 vertices left
            if (path.length() >= 5)
            {
                char next_next_vertex = path[4];

                // updating the congestion levels for the current edge
                int current_index = hashFunction(current_vertex);
                Edge* current_edge = adjacency_list[current_index].getConnectedVertex();
                while (current_edge != nullptr)
                {
                    if (current_edge->getVertexId() == next_vertex)
                    {
                        current_edge->setCongestion(current_edge->getCongestion() - 1);
                        cout << red << "Decreased congestion on edge " << magenta << current_vertex << pink << " -> " << magenta << next_vertex << red << " to " << current_edge->getCongestion() << endl;
                        break;
                    }
                    current_edge = current_edge->getNext();
                }

                // updating the congestion levels for the next edge
                int next_index = hashFunction(next_vertex);
                Edge* next_edge = adjacency_list[next_index].getConnectedVertex();
                while (next_edge != nullptr)
                {
                    if (next_edge->getVertexId() == next_next_vertex)
                    {
                        next_edge->setCongestion(next_edge->getCongestion() + 1);
						cout << green << "Increased congestion on edge " << magenta << next_vertex << pink << " -> " << magenta << next_next_vertex << green << " to " << next_edge->getCongestion() << endl;
                        break;
                    }
                    next_edge = next_edge->getNext();
                }

                // setting the new path
                string new_path = path.substr(2);
                temp->setpath(new_path);
				cout << pink << "Vehicle " << magenta << setw(4) << temp->getVId() << pink << " New Path: " << reset;
				for (int i = 0; i < new_path.length(); i += 2)
				{
					cout << magenta << new_path[i] << pink;
					if (i != new_path.length() - 1)
					{
						cout << "->";
					}
				}
                cout << endl;
            }
            // exactly 2 vertices left
            else if (path.length() == 3)
            {
                // moving the car from 1->2 and updating paths accordingly without change in congestion levels
                string new_path = path.substr(2);
                temp->setpath(new_path);
				cout << pink << "Vehicle " << magenta << setw(4) << temp->getVId() << pink << " New Path: " << reset;
                for (int i = 0; i < new_path.length(); i += 2)
                {
                    cout << magenta << new_path[i] << pink;
                    if (i != new_path.length() - 1)
                    {
                        cout << "->";
                    }
                }
                cout << endl;
            }

            // moving to the next vehicle
            temp = temp->getNext();
        }
        cout << yellow << "+          ---------------------------          +" << reset << endl;
    }

    void displayAllPaths(char start, char end)
    {
        const int size = 26;

        // array to store the current path
        char paths[size];

        // an array keep track of visisted vertices
        bool visited[size] = { false };

        // initializing the current path index in the path
        int pathIdx = 0;

        recursiveDFS(start, end, paths, visited, pathIdx);
    }

    ~Traffic_System()
    {
        while (vehicle_List)
        {
            Vehicle* temp = vehicle_List;
            vehicle_List = vehicle_List->getNext();
            delete temp;
        }
    }
};

int main()
{
    Traffic_System TSyestem;
    TSyestem.initAdjacencyList();
    TSyestem.setRoadClosures();
    TSyestem.setSignalTime();
    TSyestem.setEmergencyVehicle();
    TSyestem.setVehiclesList();
    TSyestem.setVehiclesPath();
    TSyestem.setConjestions();

    while (true)
    {
        int choice;
        do
        {
            system("CLS");
            cout << yellow << "+-----------------------------------------------+" << endl;
            cout << "+------The Smart Traffic Management System------+" << endl;
            cout << "+-----------------------------------------------+" << cyan << endl;
            cout << "1          " << "Display City Traffic Network" << "         1" << endl;
            cout << "2               " << "Add or Update Edge" << "              2" << endl;
            cout << "3             " << "Traffic Signal Status" << "             3" << endl;
            cout << "4           " << "Display Congestion Status" << "           4" << endl;
            cout << "5             " << "Display Blocked Roads" << "             5" << endl;
            cout << "6              " << "Route All Vehicles" << "               6" << endl;
            cout << "7            " << "Route Emergency Vehicle" << "            7" << endl;
            cout << "8               " << "Mark Road Blocked" << "               8" << endl;
            cout << "9          " << "Stimulate All Possible Paths" << "         9" << endl;
            cout << "10          " << "Stimulate Movment of Cars" << "          10" << endl;
            cout << "11                     " << "Quit" << "                    11" << endl;
            cout << yellow << "+-----------------------------------------------+" << reset << endl;
            cout << cyan << "Enter Your Choice:                             " << yellow;
            cin >> choice;
            cout << "+-----------------------------------------------+" << reset << endl;

        } while (choice < 1 || choice > 11);

        if (choice == 1)
        {
            cout << yellow << "+------------The City Traffic Network-----------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            TSyestem.displayTrafficNetwrok();

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 2)
        {
            cout << yellow << "+----------------Add/Update Edge----------------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            char st_vertex, en_vertex;
            int tt;
            cout << magenta << "Starting Vertex:                                ";
            cin >> st_vertex;
            cout << magenta << "Ending Vertex:                                  ";
            cin >> en_vertex;
            cout << pink << "Travel Time:                                   ";
            cin >> tt;

            TSyestem.addEdge(toupper(st_vertex), toupper(en_vertex), tt);

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 3)
        {
            cout << yellow << "+--------Current Intersection Green Times-------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            TSyestem.displaySignalTime();

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 4)
        {
            cout << yellow << "+-----------Current Conjestion Levels-----------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            TSyestem.displayConjestion();

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 5)
        {
            cout << yellow << "+-------------Current Blocked Roads-------------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            TSyestem.displayBlockedRaod();

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 6)
        {
            cout << yellow << "+------Simulating In Order Vehicle Routing------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            do
            {
                cout << cyan << "Using Algo A* or Dijkstra [1, 2]:               " << yellow;
                cin >> choice;

                cout << yellow << "+-----------------------------------------------+" << reset << endl;
            } while (choice != 1 && choice != 2);

            Vehicle* temp = TSyestem.getVehicleList();
            if (choice == 1)
            {
                while (temp != nullptr)
                {
                    cout << pink << "Best Path for " << magenta << setw(4) << temp->getVId() << pink << " from " << magenta << temp->getRouteStart() << pink << " -> " << magenta << temp->getRouteEnd() << pink << " is: " << reset;

                    string path = TSyestem.aStar(temp->getRouteStart(), temp->getRouteEnd());
                    if (path != "" && path != "No path found.")
                    {
                        for (int i = 0; i < path.length(); i += 2)
                        {
                            cout << magenta << path[i] << pink;
                            if (i != path.length() - 1)
                            {
                                cout << "->";
                            }
                        }
                        cout << endl;
                    }
                    else
                    {
                        cout << red << path << reset << endl;
                    }

                    temp = temp->getNext();
                }

                cout << yellow << "+-----------------------------------------------+" << reset << endl;
            }
            else
            {
                while (temp != nullptr)
                {
                    cout << pink << "Best Path for " << magenta << setw(4) << temp->getVId() << pink << " from " << magenta << temp->getRouteStart() << pink << " -> " << magenta << temp->getRouteEnd() << pink << " is: " << reset;

                    string path = TSyestem.dijkstra(temp->getRouteStart(), temp->getRouteEnd());
                    if (path != "" && path != "No path found.")
                    {
                        for (int i = 0; i < path.length(); i += 2)
                        {
                            cout << magenta << path[i] << pink;
                            if (i != path.length() - 1)
                            {
                                cout << "->";
                            }
                        }
                        cout << endl;
                    }
                    else
                    {
                        cout << red << path << reset << endl;
                    }

                    temp = temp->getNext();
                }

                cout << yellow << "+-----------------------------------------------+" << reset << endl;
            }
        }
        else if (choice == 7)
        {
            cout << yellow << "+-----Simulating Emergency Vehicle Routing------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            char st_vertex, en_vertex;
            cout << magenta << "Starting Vertex:                                ";
            cin >> st_vertex;
            cout << magenta << "Ending Vertex:                                  ";
            cin >> en_vertex;
            cout << pink << "Best Path for " << magenta << st_vertex << pink << " -> " << magenta << en_vertex << pink << " is: " << reset;

            string path = TSyestem.aStar(st_vertex, en_vertex);
            if (path != "" && path != "No path found.")
            {
                for (int i = 0; i < path.length(); i += 2)
                {
                    cout << magenta << path[i] << pink;
                    if (i != path.length() - 1)
                    {
                        cout << "->";
                    }
                }
                cout << endl;
            }
            else
            {
                cout << red << path << reset << endl;
            }

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 8)
        {
            cout << yellow << "+----------Updating Road Blocked Status---------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            char st_vertex, en_vertex;
            cout << magenta << "Starting Vertex:                                ";
            cin >> st_vertex;
            cout << magenta << "Ending Vertex:                                  ";
            cin >> en_vertex;

            cout << yellow << "+-----------------------------------------------+" << reset << endl;

            TSyestem.markRoadBlocked(toupper(st_vertex), toupper(en_vertex));

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 9)
        {
            cout << yellow << "+--------------Simulating All Paths-------------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            char st_vertex, en_vertex;
            cout << magenta << "Starting Vertex:                                ";
            cin >> st_vertex;
            cout << magenta << "Ending Vertex:                                  ";
            cin >> en_vertex;

            cout << yellow << "+-----------------------------------------------+" << reset << endl;

            TSyestem.displayAllPaths(toupper(st_vertex), toupper(en_vertex));

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 10)
        {
            cout << yellow << "+---------Simulating Movement In Traffic--------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;

            TSyestem.stimulateMovement();

            cout << yellow << "+-----------------------------------------------+" << reset << endl;
        }
        else if (choice == 11)
        {
            cout << yellow << "+-------------------Quitting--------------------+" << endl;
            cout << "+-----------------------------------------------+" << reset << endl;
            break;
        }

        char cont;
        do
        {
            cout << cyan << "Do You Want To Continue? " << yellow << "(" << green << "Y" << yellow << "/" << red << "N" << yellow << "):                 " << yellow;
            cin >> cont;
            cout << reset;
        } while (cont != 'Y' && cont != 'y' && cont != 'N' && cont != 'n' && cout << yellow << "+-----------------------------------------------+" << reset << endl);

        if (cont == 'N' || cont == 'n')
        {
            cout << yellow << "+-----------------------------------------------+" << reset << endl;
            break;
        }
    }

    cout << yellow << "+--------Thank You For Using The System!--------+" << endl;
    cout << "+-----------------------------------------------+" << reset << endl;

    return 0;
}