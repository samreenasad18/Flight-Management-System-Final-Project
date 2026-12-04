#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX_SIZE = 100;
const int MAX_AIRPORTS = 50;
const int MAX_LEGS = 4;
const int MAX_ROUTES = 100;

struct flight
{
	int id;
	string source;
	string destination;
	string airline;
	int departureTime;
	int arrivalTime;
	double flightDuration;
	double ticketPrice;
	string status;
	int delayMinutes;     // used by the departure queue (phase 2)
	int priorityScore;    // used by the departure queue (phase 2)
};

struct node
{
	flight data;
	node* left;
	node* right;
	node* p;

	node(flight f)
	{
		data = f;
		left = nullptr;
		right = nullptr;
		p = nullptr;
	}
};

int toHHMM(int m)  // in HHMM e.g: 570 minutes to 930
{
	return m / 60 * 100 + m % 60;
}

int toMin(int t)  // in minutes e.g: 9:30 to 570 minutes
{
	return t / 100 * 60 + t % 100;
}

void PrintTime(int m)
{
	int h = m / 60;
	int min = m % 60;
	if (h < 10)
		cout << "0";
	cout << h << ":";
	if (min < 10)
		cout << "0";
	cout << min;
}

// phase 1 print (BST database)
void PrintFlight(flight f)
{
	cout << endl;
	cout << " flight id: " << f.id << " , " << " source " << f.source
		<< " , " << " destination " << f.destination << " , " << " ticket price " <<
		f.ticketPrice << " , " << " airline " << f.airline << " , " << " status " << f.status << endl;
	cout << " departure time: "; PrintTime(f.departureTime);
	cout << " | " << " duration: " << f.flightDuration;
	cout << " | " << " arrival time: ";
	PrintTime(f.arrivalTime);
	cout << endl;
}

// phase 2 print (departure queue)
void PrintQueueFlight(flight f)
{
	cout << endl;
	cout << " flight id: " << f.id << " , source " << f.source
		<< " , destination " << f.destination << " , airline " << f.airline
		<< " , ticket price " << f.ticketPrice << endl;
	cout << " departure time: "; PrintTime(f.departureTime);
	cout << " | duration: " << f.flightDuration;
	cout << " | arrival time: "; PrintTime(f.arrivalTime);
	cout << endl;
	cout << " status: " << f.status << " | delay minutes: " << f.delayMinutes
		<< " | priority score: " << f.priorityScore << endl;
}

int calETA(int departure, double duration)
{
	int durMin = (int)(duration * 60 + 0.5);
	return (departure + durMin) % 1440;
}

// removes extra spaces from start and end of a string (old files had " Scheduled ")
string trim(string s)
{
	while (!s.empty() && s[0] == ' ')
		s.erase(0, 1);
	while (!s.empty() && s[s.size() - 1] == ' ')
		s.erase(s.size() - 1, 1);
	return s;
}

int readTime(string message)
{
	int t;
	while (true)
	{
		cout << message;
		cin >> t;
		if (t >= 0 && t / 100 <= 23 && t % 100 <= 59)
		{
			return toMin(t);
		}
		cout << " invalid format!! use 24hr format (e.g 930 for 9:30am and 1430 for 2:30pm!!! " << endl;
	}
}

// ---------------------------------------------------------------
//  PHASE 1 : BST  (master flight database)
// ---------------------------------------------------------------
class bst
{
public:
	node* root;
	bst()
	{
		root = nullptr;
	}
	void insert(flight f)
	{
		node* y = nullptr;
		node* x = root;

		while (x != nullptr)
		{
			y = x;
			if (f.id < x->data.id)
				x = x->left;
			else
				x = x->right;
		}

		node* z = new node(f);
		z->p = y;
		if (y == nullptr)
			root = z;
		else if (z->data.id < y->data.id)
			y->left = z;
		else
			y->right = z;
	}

	node* search(int id)
	{
		node* x = root;
		while (x != nullptr && x->data.id != id)
		{
			if (id < x->data.id)
				x = x->left;
			else
				x = x->right;
		}
		return x;
	}

	node* minimum(node* x)
	{
		while (x->left != nullptr)
			x = x->left;
		return x;
	}

	void transplant(node* u, node* v)
	{
		if (u->p == nullptr)
			root = v;
		else if (u == u->p->left)
			u->p->left = v;
		else
			u->p->right = v;

		if (v != nullptr)
			v->p = u->p;
	}

	void deleteNode(int id)
	{
		node* z = search(id);
		if (z == nullptr)
		{
			cout << " flight id do not exsist in FMS!!! " << endl;
			return;
		}

		if (z->left == nullptr)                 // leaf, or only right child
			transplant(z, z->right);
		else if (z->right == nullptr)           // only left child
			transplant(z, z->left);
		else                                    // two children
		{
			node* y = minimum(z->right);        // inorder successor
			if (y->p != z)
			{
				transplant(y, y->right);
				y->right = z->right;
				y->right->p = y;
			}
			transplant(z, y);
			y->left = z->left;
			y->left->p = y;
		}
		delete z;
	}

	void inorder(node* x)
	{
		if (x != nullptr)
		{
			inorder(x->left);
			PrintFlight(x->data);
			inorder(x->right);
		}
	}

	void display()
	{
		if (root == nullptr)
		{
			cout << " no flights " << endl;
			return;
		}
		inorder(root);
	}

	void save(node* x, ofstream& file)
	{
		if (x != nullptr)
		{
			file << x->data.id << "," << x->data.source << ","
				<< x->data.destination << ","
				<< x->data.airline << "," << toHHMM(x->data.departureTime) << ","
				<< toHHMM(x->data.arrivalTime) << "," << x->data.flightDuration << ","
				<< x->data.ticketPrice << ","
				<< x->data.status << endl;
			save(x->left, file);
			save(x->right, file);
		}
	}

	void savetofile(string filename)
	{
		ofstream file(filename);
		save(root, file);
		cout << " flights have been added to " << filename << endl;
		cout << endl;
	}

	int loadfromfile(string filename)
	{
		ifstream file(filename);
		int count = 0;
		flight f;
		char next;
		int t;
		while (file >> f.id)
		{
			file >> next;
			// next stores the comma, otherwise source would read it too
			getline(file, f.source, ',');
			getline(file, f.destination, ',');
			getline(file, f.airline, ',');
			file >> t >> next;
			f.departureTime = toMin(t);
			file >> t >> next;
			f.arrivalTime = toMin(t);
			file >> f.flightDuration >> next;
			file >> f.ticketPrice >> next;
			getline(file, f.status);
			f.status = trim(f.status);
			f.delayMinutes = 0;
			f.priorityScore = 0;

			insert(f);
			count++;
		}
		return count;
	}
};

// ---------------------------------------------------------------
//  PHASE 3 : GRAPH  (airports = vertices, heap flights = edges)
// ---------------------------------------------------------------
struct edgeNode
{
	int flightId;     // the edge is labelled with the flight id
	int to;           // index of destination airport
	edgeNode* next;
};

class airportGraph
{
public:
	string names[MAX_AIRPORTS];
	edgeNode* adj[MAX_AIRPORTS];   // adjacency list of every airport
	int V;

	// storage used by the DFS (all routes)
	int routeCount;
	bool tooMany;
	int routeLegs[MAX_ROUTES];
	int routeFare[MAX_ROUTES];
	int routeAir[MAX_ROUTES][MAX_LEGS + 1];
	int routeFlt[MAX_ROUTES][MAX_LEGS];
	int curAir[MAX_LEGS + 1];
	int curFlt[MAX_LEGS];
	bool onPath[MAX_AIRPORTS];

	airportGraph()
	{
		V = 0;
		routeCount = 0;
		tooMany = false;
		for (int i = 0; i < MAX_AIRPORTS; i++)
		{
			adj[i] = nullptr;
			onPath[i] = false;
		}
	}

	int getIndex(string name)
	{
		for (int i = 0; i < V; i++)
		{
			if (names[i] == name)
				return i;
		}
		return -1;
	}

	// returns the index of the airport, adds it if it is new
	int addAirport(string name)
	{
		int idx = getIndex(name);
		if (idx != -1)
			return idx;
		if (V == MAX_AIRPORTS)
			return -1;
		names[V] = name;
		adj[V] = nullptr;
		V++;
		return V - 1;
	}

	// every airport used by a flight in the BST becomes a vertex
	void addAirportsFromTree(node* x)
	{
		if (x != nullptr)
		{
			addAirportsFromTree(x->left);
			addAirport(x->data.source);
			addAirport(x->data.destination);
			addAirportsFromTree(x->right);
		}
	}

	// adds one directed edge, list is kept in ascending flight id order
	void addEdge(string src, string dst, int id)
	{
		int u = addAirport(src);
		int v = addAirport(dst);
		if (u == -1 || v == -1)
		{
			cout << " airport limit reached! flight " << id << " not added to network " << endl;
			return;
		}

		edgeNode* e = new edgeNode;
		e->flightId = id;
		e->to = v;
		e->next = nullptr;

		if (adj[u] == nullptr || id < adj[u]->flightId)
		{
			e->next = adj[u];
			adj[u] = e;
		}
		else
		{
			edgeNode* x = adj[u];
			while (x->next != nullptr && x->next->flightId < id)
				x = x->next;
			e->next = x->next;
			x->next = e;
		}
	}

	// removes the edge of a flight (airports stay in the network)
	void removeEdge(int id)
	{
		for (int u = 0; u < V; u++)
		{
			edgeNode* prev = nullptr;
			edgeNode* x = adj[u];
			while (x != nullptr)
			{
				if (x->flightId == id)
				{
					if (prev == nullptr)
						adj[u] = x->next;
					else
						prev->next = x->next;
					delete x;
					return;
				}
				prev = x;
				x = x->next;
			}
		}
	}

	int countEdges()
	{
		int count = 0;
		for (int u = 0; u < V; u++)
		{
			for (edgeNode* e = adj[u]; e != nullptr; e = e->next)
				count++;
		}
		return count;
	}

	// build the graph from the heap, flights missing in BST are skipped
	void buildFromHeap(flight A[], int heapSize, bst& tree)
	{
		for (int i = 1; i <= heapSize; i++)
		{
			node* r = tree.search(A[i].id);
			if (r == nullptr)
				cout << " flight " << A[i].id << " is in the heap but not in BST! skipped " << endl;
			else
				addEdge(r->data.source, r->data.destination, r->data.id);
		}
		cout << V << " airports and " << countEdges() << " flights (edges) in the network " << endl;
	}

	// fare of a flight always comes from the BST
	int fareOf(int id, bst& tree)
	{
		node* r = tree.search(id);
		if (r == nullptr)
			return 0;
		return (int)(r->data.ticketPrice + 0.5);
	}

	void displayNetwork()
	{
		if (V == 0)
		{
			cout << " network is empty " << endl;
			return;
		}
		cout << endl;
		for (int u = 0; u < V; u++)
		{
			cout << " " << names[u] << " : ";
			if (adj[u] == nullptr)
				cout << "no outgoing flights";
			for (edgeNode* e = adj[u]; e != nullptr; e = e->next)
				cout << "[flight " << e->flightId << " -> " << names[e->to] << "] ";
			cout << endl;
		}
	}

	// BFS from CLRS, d[v] = legs from source (-1 = unreachable)
	void bfs(int s, int d[], int parent[], int viaFlight[])
	{
		const int WHITE = 0, GRAY = 1, BLACK = 2;
		int color[MAX_AIRPORTS];
		int Q[MAX_AIRPORTS];
		int head = 0, tail = 0;

		for (int u = 0; u < V; u++)
		{
			color[u] = WHITE;
			d[u] = -1;
			parent[u] = -1;
			viaFlight[u] = 0;
		}
		color[s] = GRAY;
		d[s] = 0;
		parent[s] = -1;
		Q[tail] = s;          // ENQUEUE
		tail++;

		while (head < tail)   // while Q is not empty
		{
			int u = Q[head];  // DEQUEUE
			head++;
			for (edgeNode* e = adj[u]; e != nullptr; e = e->next)
			{
				int v = e->to;
				if (color[v] == WHITE)
				{
					color[v] = GRAY;
					d[v] = d[u] + 1;
					parent[v] = u;
					viaFlight[v] = e->flightId;
					Q[tail] = v;
					tail++;
				}
			}
			color[u] = BLACK;
		}
	}

	void reachableAirports(string srcName)
	{
		int s = getIndex(srcName);
		if (s == -1)
		{
			cout << " airport not found! " << endl;
			return;
		}
		int d[MAX_AIRPORTS], parent[MAX_AIRPORTS], via[MAX_AIRPORTS];
		bfs(s, d, parent, via);

		cout << " airports reachable from " << names[s] << " : " << endl;
		int found = 0;
		for (int v = 0; v < V; v++)
		{
			if (v != s && d[v] != -1)
			{
				cout << "   " << names[v] << " (" << d[v] << " legs)" << endl;
				found++;
			}
		}
		if (found == 0)
			cout << "   none " << endl;
	}

	void fewestLegRoute(string srcName, string dstName, bst& tree)
	{
		int s = getIndex(srcName);
		int t = getIndex(dstName);
		if (s == -1 || t == -1)
		{
			cout << " airport not found! " << endl;
			return;
		}
		if (s == t)
		{
			cout << " source and destination are the same airport! " << endl;
			return;
		}
		int d[MAX_AIRPORTS], parent[MAX_AIRPORTS], via[MAX_AIRPORTS];
		bfs(s, d, parent, via);

		if (d[t] == -1)
		{
			cout << " no route from " << names[s] << " to " << names[t] << endl;
			return;
		}

		// walk back from destination using parent[] (no recursion)
		int pathAir[MAX_AIRPORTS];
		int pathFlt[MAX_AIRPORTS];
		int n = 0;
		int v = t;
		while (v != s)
		{
			pathAir[n] = v;
			pathFlt[n] = via[v];
			n++;
			v = parent[v];
		}

		// display from source to destination
		int fare = 0;
		cout << " fewest-leg route: " << names[s];
		for (int i = n - 1; i >= 0; i--)
		{
			cout << " -> " << names[pathAir[i]];
			fare = fare + fareOf(pathFlt[i], tree);
		}
		cout << endl;
		cout << " flights: ";
		for (int i = n - 1; i >= 0; i--)
		{
			cout << pathFlt[i];
			if (i > 0)
				cout << " -> ";
		}
		cout << endl;
		cout << " legs: " << d[t] << " | total fare: " << fare << endl;
	}

	// DFS with backtracking: stop at destination, max 4 legs, no repeated airport
	void dfsVisit(int u, int t, int legs, int fare, bst& tree)
	{
		if (u == t)
		{
			if (routeCount < MAX_ROUTES)
			{
				routeLegs[routeCount] = legs;
				routeFare[routeCount] = fare;
				for (int i = 0; i <= legs; i++)
					routeAir[routeCount][i] = curAir[i];
				for (int i = 0; i < legs; i++)
					routeFlt[routeCount][i] = curFlt[i];
				routeCount++;
			}
			else
				tooMany = true;
			return;
		}
		if (legs == MAX_LEGS)
			return;

		onPath[u] = true;
		for (edgeNode* e = adj[u]; e != nullptr; e = e->next)
		{
			int v = e->to;
			if (!onPath[v])
			{
				curAir[legs + 1] = v;
				curFlt[legs] = e->flightId;
				dfsVisit(v, t, legs + 1, fare + fareOf(e->flightId, tree), tree);
			}
		}
		onPath[u] = false;     // backtrack
	}

	void allRoutes(string srcName, string dstName, bst& tree)
	{
		int s = getIndex(srcName);
		int t = getIndex(dstName);
		if (s == -1 || t == -1)
		{
			cout << " airport not found! " << endl;
			return;
		}
		if (s == t)
		{
			cout << " source and destination are the same airport! " << endl;
			return;
		}

		routeCount = 0;
		tooMany = false;
		for (int i = 0; i < V; i++)
			onPath[i] = false;
		curAir[0] = s;
		dfsVisit(s, t, 0, 0, tree);

		if (routeCount == 0)
		{
			cout << " no route from " << names[s] << " to " << names[t] << endl;
			return;
		}

		int lowest = routeFare[0];
		for (int r = 1; r < routeCount; r++)
		{
			if (routeFare[r] < lowest)
				lowest = routeFare[r];
		}

		cout << " " << routeCount << " routes found (max " << MAX_LEGS << " legs): " << endl;
		for (int r = 0; r < routeCount; r++)
		{
			cout << endl;
			cout << " route " << r + 1 << ": ";
			for (int i = 0; i <= routeLegs[r]; i++)
			{
				cout << names[routeAir[r][i]];
				if (i < routeLegs[r])
					cout << " -> ";
			}
			cout << endl;
			cout << "   flights: ";
			for (int i = 0; i < routeLegs[r]; i++)
			{
				cout << routeFlt[r][i];
				if (i < routeLegs[r] - 1)
					cout << " -> ";
			}
			cout << " | legs: " << routeLegs[r] << " | total fare: " << routeFare[r];
			if (routeFare[r] == lowest)
				cout << "   <-- LOWEST FARE";
			cout << endl;
		}
		if (tooMany)
			cout << endl << " (only the first " << MAX_ROUTES << " routes are stored) " << endl;
	}
};

// ---------------------------------------------------------------
//  PHASE 2 : MAX-HEAP  (departure priority queue)
// ---------------------------------------------------------------
int calScore(flight f)
{
	int base = 100;
	if (f.status == "Emergency")
		base = 300;
	else if (f.status == "Delayed")
		base = 200;
	return base + f.delayMinutes;
}

bool higher(flight a, flight b)
{
	if (a.priorityScore != b.priorityScore)
		return a.priorityScore > b.priorityScore;
	// higher score comes first
	if (a.departureTime != b.departureTime)
		return a.departureTime < b.departureTime;
	// same score: earlier departure comes first
	return a.id < b.id;
	// same score and departure: lower id comes first
}

void Heapify(flight A[], int i, int heapSize)
{
	int left = 2 * i;
	int right = 2 * i + 1;

	int largest = i;

	if (left <= heapSize && higher(A[left], A[i]))
	{
		largest = left;
	}

	if (right <= heapSize && higher(A[right], A[largest]))
	{
		largest = right;
	}

	if (largest != i)
	{
		swap(A[i], A[largest]);

		Heapify(A, largest, heapSize);
	}
}

void BuildHeap(flight A[], int n, int& heapSize)
{
	heapSize = n;

	for (int i = n / 2; i >= 1; i--)
	{
		Heapify(A, i, heapSize);
	}
}

flight HeapExtractMax(flight A[], int& heapSize)
{
	flight max = A[1];

	A[1] = A[heapSize];

	heapSize--;

	Heapify(A, 1, heapSize);

	return max;
}

void HeapIncreaseKey(flight A[], int i, flight key, int heapSize)
{
	if (i < 1 || i > heapSize)
	{
		cout << " invalid index!" << endl;
		return;
	}

	if (key.priorityScore < A[i].priorityScore)
	{
		cout << " new priority is smaller than current priority!" << endl;
		return;
	}

	A[i] = key;

	while (i > 1 && higher(A[i], A[i / 2]))
	{
		swap(A[i], A[i / 2]);

		i = i / 2;
	}
}

void MaxHeapInsert(flight A[], int& heapSize, flight key)
{
	if (heapSize == MAX_SIZE)
	{
		cout << " queue is full!" << endl;
		return;
	}

	heapSize++;

	A[heapSize] = key;

	HeapIncreaseKey(A, heapSize, key, heapSize);
}

// removes the element at index i (used when a queued flight is cancelled)
void HeapDelete(flight A[], int i, int& heapSize)
{
	if (i < 1 || i > heapSize)
		return;

	A[i] = A[heapSize];
	heapSize--;

	if (i > heapSize)      // the last element was removed, nothing to fix
		return;

	int j = i;
	while (j > 1 && higher(A[j], A[j / 2]))   // moved element may go up
	{
		swap(A[j], A[j / 2]);
		j = j / 2;
	}
	Heapify(A, i, heapSize);                  // or it may go down
}

int findFlight(flight A[], int heapSize, int id)
{
	for (int i = 1; i <= heapSize; i++)
	{
		if (A[i].id == id)
			return i;
	}
	return 0;
}

int loadQueue(string filename, flight A[])
{
	ifstream file(filename);
	int count = 0;
	flight f;
	char next;
	int t;
	while (count < MAX_SIZE && file >> f.id)
	{
		file >> next;
		getline(file, f.source, ',');
		getline(file, f.destination, ',');
		getline(file, f.airline, ',');
		file >> t >> next;
		f.departureTime = toMin(t);
		file >> t >> next;
		f.arrivalTime = toMin(t);
		file >> f.flightDuration >> next;
		file >> f.ticketPrice >> next;
		getline(file, f.status, ',');
		f.status = trim(f.status);
		file >> f.delayMinutes >> next;
		file >> f.priorityScore;   // old value is read but not trusted

		if (f.status == "Scheduled")
			f.delayMinutes = 0;
		if (f.delayMinutes < 0)
			f.delayMinutes = 0;
		if (f.delayMinutes > 99)
			f.delayMinutes = 99;

		f.priorityScore = calScore(f);   // recalculated from status and delay
		count++;
		A[count] = f;
	}
	return count;
}

// heap array order is enough, because BuildHeap rebuilds it on loading
void saveQueue(string filename, flight A[], int heapSize)
{
	ofstream file(filename);
	for (int i = 1; i <= heapSize; i++)
	{
		file << A[i].id << "," << A[i].source << "," << A[i].destination << ","
			<< A[i].airline << "," << toHHMM(A[i].departureTime) << ","
			<< toHHMM(A[i].arrivalTime) << "," << A[i].flightDuration << ","
			<< A[i].ticketPrice << "," << A[i].status << ","
			<< A[i].delayMinutes << "," << A[i].priorityScore << endl;
	}
	cout << " queue has been saved to " << filename << endl;
}

// ---------------------------------------------------------------
//  PHASE 2 operations (they keep the BST and the graph in sync)
// ---------------------------------------------------------------
void registerFlight(bst& tree, bst& postponedTree, flight A[], int& heapSize, airportGraph& g)
{
	if (heapSize == MAX_SIZE)
	{
		cout << " queue is full! " << endl;
		return;
	}

	int id;
	cout << " enter flight id to register in departure queue: ";
	cin >> id;

	node* result = tree.search(id);
	if (result == nullptr)
	{
		if (postponedTree.search(id) != nullptr)
			cout << " flight " << id << " is postponed! first reactivate it " << endl;
		else
			cout << " flight " << id << " not found! first insert it in BST " << endl;
		return;
	}

	if (findFlight(A, heapSize, id) != 0)
	{
		cout << " flight id already exists in the queue!!! " << endl;
		return;
	}

	flight f = result->data;
	if (f.status != "Scheduled" && f.status != "Delayed")
	{
		cout << " only Scheduled or Delayed flights can be registered! (current status: "
			<< f.status << ") " << endl;
		return;
	}

	if (f.status == "Delayed")
	{
		cout << " delay minutes (1 to 99): ";
		cin >> f.delayMinutes;
		while (f.delayMinutes < 1 || f.delayMinutes > 99)
		{
			cout << " invalid delay!!! enter between 1 and 99: ";
			cin >> f.delayMinutes;
		}
	}
	else
		f.delayMinutes = 0;

	f.priorityScore = calScore(f);

	MaxHeapInsert(A, heapSize, f);
	g.addEdge(f.source, f.destination, f.id);     // one edge for this flight
	cout << " flight inserted successfully! priority score: " << f.priorityScore << endl;
	saveQueue("priorityflights.txt", A, heapSize);
}

void viewNext(flight A[], int heapSize)
{
	if (heapSize < 1)
	{
		cout << " no flights are waiting in the queue! " << endl;
		return;
	}
	PrintQueueFlight(A[1]);
}

void clearFlight(bst& tree, flight A[], int& heapSize, airportGraph& g)
{
	if (heapSize < 1)
	{
		cout << " no flights are waiting in the queue! nothing to clear " << endl;
		return;
	}

	int id;
	cout << " enter flight id to clear: ";
	cin >> id;

	int i = findFlight(A, heapSize, id);
	if (i == 0)
	{
		cout << " flight " << id << " not found in the queue! (not registered or already cleared) " << endl;
		return;
	}

	flight f = A[i];
	HeapDelete(A, i, heapSize);   // heap property is restored inside
	cout << " flight cleared for takeoff: ";
	PrintQueueFlight(f);

	g.removeEdge(f.id);       // flight is not available for routes anymore

	// record stays in the BST, status goes back to Scheduled so it can be registered again
	node* result = tree.search(f.id);
	if (result != nullptr)
	{
		result->data.status = "Scheduled";
		tree.savetofile("flights.txt");
	}
	saveQueue("priorityflights.txt", A, heapSize);
}

void declareEmergency(bst& tree, flight A[], int heapSize)
{
	int id;
	cout << " enter flight id: ";
	cin >> id;

	int i = findFlight(A, heapSize, id);
	if (i == 0)
	{
		cout << " flight " << id << " not found in the queue! (not registered or already cleared) " << endl;
		return;
	}
	if (A[i].status == "Emergency")
	{
		cout << " flight " << id << " is already an Emergency! " << endl;
		return;
	}

	flight f = A[i];
	f.status = "Emergency";
	f.priorityScore = calScore(f);
	HeapIncreaseKey(A, i, f, heapSize);
	cout << " flight " << id << " is now an Emergency. new priority score: " << f.priorityScore << endl;

	node* result = tree.search(id);
	if (result != nullptr)
	{
		result->data.status = "Emergency";
		tree.savetofile("flights.txt");
	}
	saveQueue("priorityflights.txt", A, heapSize);
}

void reportDelay(bst& tree, flight A[], int heapSize)
{
	int id, minutes;
	cout << " enter flight id: ";
	cin >> id;

	int i = findFlight(A, heapSize, id);
	if (i == 0)
	{
		cout << " flight " << id << " not found in the queue! (not registered or already cleared) " << endl;
		return;
	}

	cout << " additional delay minutes: ";
	cin >> minutes;
	if (minutes < 1)
	{
		cout << " delay must be at least 1 minute! " << endl;
		return;
	}
	if (A[i].delayMinutes + minutes > 99)
	{
		cout << " total delay cannot go above 99 minutes! (current delay: "
			<< A[i].delayMinutes << ") " << endl;
		return;
	}

	flight f = A[i];
	f.delayMinutes = f.delayMinutes + minutes;
	if (f.status == "Scheduled")
		f.status = "Delayed";
	f.priorityScore = calScore(f);
	HeapIncreaseKey(A, i, f, heapSize);
	cout << " flight " << id << " total delay: " << f.delayMinutes
		<< " minutes. new priority score: " << f.priorityScore << endl;

	node* result = tree.search(id);
	if (result != nullptr)
	{
		result->data.status = f.status;
		tree.savetofile("flights.txt");
	}
	saveQueue("priorityflights.txt", A, heapSize);
}

// works on a temporary copy, so the real heap does not change
void displayBoard(flight A[], int heapSize)
{
	if (heapSize < 1)
	{
		cout << " no flights are waiting in the queue! " << endl;
		return;
	}

	flight B[MAX_SIZE + 1];
	for (int i = 1; i <= heapSize; i++)
		B[i] = A[i];
	int size = heapSize;

	cout << endl;
	int pos = 1;
	while (size >= 1)
	{
		flight f = HeapExtractMax(B, size);
		cout << " " << pos << ". flight id: " << f.id << " , destination " << f.destination
			<< " , airline " << f.airline << " , status " << f.status
			<< " , score " << f.priorityScore;
		cout << " , departure: "; PrintTime(f.departureTime);
		cout << " , arrival: "; PrintTime(f.arrivalTime);
		cout << endl;
		pos++;
	}
}

void runwayMenu(bst& tree, bst& postponedTree, flight A[], int& heapSize, airportGraph& g)
{
	int choice;
	do
	{
		cout << endl;
		cout << "   RUNWAY COMMAND " << endl;
		cout << endl;
		cout << " 1. Register Flight" << endl;
		cout << " 2. View Next Flight" << endl;
		cout << " 3. Clear Flight for Takeoff" << endl;
		cout << " 4. Declare Emergency" << endl;
		cout << " 5. Report Flight Delay" << endl;
		cout << " 6. Display Departure Board" << endl;
		cout << " 7. Back to Main Menu" << endl;
		cout << " Enter your choice: ";
		cin >> choice;
		cout << endl;
		switch (choice)
		{
		case 1:
			registerFlight(tree, postponedTree, A, heapSize, g);
			break;
		case 2:
			viewNext(A, heapSize);
			break;
		case 3:
			clearFlight(tree, A, heapSize, g);
			break;
		case 4:
			declareEmergency(tree, A, heapSize);
			break;
		case 5:
			reportDelay(tree, A, heapSize);
			break;
		case 6:
			displayBoard(A, heapSize);
			break;
		case 7:
			break;
		default:
			cout << " Invalid choice!" << endl;
		}
	} while (choice != 7);
}

// ---------------------------------------------------------------
//  PHASE 3 menu
// ---------------------------------------------------------------
string readAirport(string message)
{
	string s;
	cout << message;
	getline(cin, s);
	return trim(s);
}

void networkMenu(bst& tree, airportGraph& g)
{
	int choice;
	do
	{
		cout << endl;
		cout << "   AIRPORT NETWORK " << endl;
		cout << endl;
		cout << " 1. Display Network" << endl;
		cout << " 2. Reachable Airports (BFS)" << endl;
		cout << " 3. Fewest-Leg Route (BFS)" << endl;
		cout << " 4. All Routes (DFS)" << endl;
		cout << " 5. Back to Main Menu" << endl;
		cout << " Enter your choice: ";
		cin >> choice;
		cout << endl;
		switch (choice)
		{
		case 1:
			g.displayNetwork();
			break;
		case 2:
		{
			cin.ignore();
			string src = readAirport(" source airport: ");
			g.reachableAirports(src);
			break;
		}
		case 3:
		{
			cin.ignore();
			string src = readAirport(" source airport: ");
			string dst = readAirport(" destination airport: ");
			g.fewestLegRoute(src, dst, tree);
			break;
		}
		case 4:
		{
			cin.ignore();
			string src = readAirport(" source airport: ");
			string dst = readAirport(" destination airport: ");
			g.allRoutes(src, dst, tree);
			break;
		}
		case 5:
			break;
		default:
			cout << " Invalid choice!" << endl;
		}
	} while (choice != 5);
}

// ---------------------------------------------------------------
//  PHASE 1 operations
// ---------------------------------------------------------------
void updateflight(bst& tree, bst& postponedTree, flight A[], int& heapSize, airportGraph& g)
{
	int id, choice = 0;
	cout << " enter flight id to update: ";
	cin >> id;

	if (postponedTree.search(id) != nullptr)
	{
		cout << " flight is in postponed flights so first reactivate it!!!" << endl;
		return;
	}
	// store the node data
	node* result = tree.search(id);
	if (result == nullptr)
	{
		cout << " flight " << id << " not found.\n";
		return;
	}
	int inQueue = findFlight(A, heapSize, id);   // 0 if not in the departure queue

	while (choice < 1 || choice>3)
	{
		cout << " status update (1 = delayed, 2 = early, 3 = cancelled): ";
		cin >> choice;
	}

	if (inQueue != 0 && choice != 3)
	{
		cout << " flight is in the departure queue! update it from Runway Command (only cancel is allowed here) " << endl;
		return;
	}

	if (choice == 1 || choice == 2)
	{
		double hours = 0;
		while (hours <= 0)
		{
			if (choice == 1)
				cout << " delay for how many hours? ";
			else
				cout << " early for how many hours? ";
			cin >> hours;
		}
		int oldETA = result->data.arrivalTime;
		int changemin = (int)(hours * 60 + 0.5);
		int newETA;

		if (choice == 1)
		{
			newETA = (oldETA + changemin) % 1440;
			// 1410 + 60 = 1470, 1470 % 1440 = 30 = 00:30
			result->data.status = "Delayed";
		}
		else
		{
			newETA = oldETA - changemin;
			if (newETA < 0)
				newETA = newETA + 1440;
			result->data.status = "Early";
		}

		result->data.arrivalTime = newETA;
		cout << " flight " << id << " is " << result->data.status << endl;
		cout << " old ETA: ";
		PrintTime(oldETA);
		cout << endl;
		if (choice == 1)
			cout << " delay time: " << hours << endl;
		else
			cout << " early time: " << hours << endl;
		cout << " newETA: ";
		PrintTime(newETA);
		cout << endl;
	}
	else
	{
		tree.deleteNode(id);
		cout << " flight " << id << " is cancelled from FMS " << endl;

		if (inQueue != 0)      // also remove it from the heap and the graph
		{
			HeapDelete(A, inQueue, heapSize);
			g.removeEdge(id);
			cout << " flight " << id << " is also removed from departure queue and network " << endl;
			saveQueue("priorityflights.txt", A, heapSize);
		}
	}
	tree.savetofile("flights.txt");
}

void showtrees(bst& active, bst& postponed)
{
	cout << endl;
	cout << " active flights: ";
	cout << endl;
	active.display();
	cout << endl;
	cout << endl;
	cout << " postponed flights: ";
	cout << endl;
	postponed.display();
	cout << endl;
}

int main()
{
	bst tree;
	bst postponedTree;
	airportGraph g;
	flight A[MAX_SIZE + 1];
	int heapSize;
	int choice;
	int submenu;

	int loaded = tree.loadfromfile("flights.txt");
	int postloaded = postponedTree.loadfromfile("postponed.txt");
	int n = loadQueue("priorityflights.txt", A);
	BuildHeap(A, n, heapSize);

	cout << loaded << " flights loaded from flights.txt " << endl;
	cout << postloaded << " postponed flights loaded from postponed.txt " << endl;
	cout << heapSize << " flights loaded from priorityflights.txt " << endl;

	// build the network: airports from the BST, edges from the heap
	g.addAirportsFromTree(tree.root);
	g.buildFromHeap(A, heapSize, tree);

	do
	{
		cout << endl;
		cout << " 1. add a flight" << endl;
		cout << endl;
		cout << " 2. search a flight" << endl;
		cout << endl;
		cout << " 3. display flights " << endl;
		cout << endl;
		cout << " 4. update flight " << endl;
		cout << endl;
		cout << " 5. SURPRISE FEATURE: Postpone a Flight" << endl;
		cout << endl;
		cout << " 6. RUNWAY COMMAND (departure queue)" << endl;
		cout << endl;
		cout << " 7. AIRPORT NETWORK (route finder)" << endl;
		cout << endl;
		cout << " 8. exit" << endl;
		cout << endl;
		cin >> choice;

		switch (choice)
		{
		case 1:
		{
			flight f;
			cout << endl;
			cout << " enter id to insert a flight! " << endl;
			cin >> f.id;

			// search first, if it exists we should not ask further data
			if (tree.search(f.id) != nullptr || postponedTree.search(f.id) != nullptr)
			{
				cout << " flight already exist in FMS!!! " << endl;
				break;
			}
			cin.ignore();
			cout << " source: ";
			getline(cin, f.source);
			cout << " destination: ";
			getline(cin, f.destination);
			cout << " airline: ";
			getline(cin, f.airline);
			f.departureTime = readTime(" departure (24-hour format, e.g. 930 for 9:30am or 1430 for 2:30pm): ");
			cout << " flight duration: ";
			cin >> f.flightDuration;
			while (f.flightDuration <= 0)
			{
				cout << " invalid duration!!! PLEASE enter again!!!";
				cin >> f.flightDuration;
			}
			cout << " ticket price: ";
			cin >> f.ticketPrice;
			while (f.ticketPrice <= 0)
			{
				cout << " invalid price!!! PLEASE enter price again here!!!";
				cin >> f.ticketPrice;
			}
			f.arrivalTime = calETA(f.departureTime, f.flightDuration);
			cout << " arrival time: ";
			PrintTime(f.arrivalTime);
			cout << endl;

			f.source = trim(f.source);
			f.destination = trim(f.destination);
			f.status = "Scheduled";
			f.delayMinutes = 0;
			f.priorityScore = 0;
			tree.insert(f);
			g.addAirport(f.source);          // airports become vertices, edge comes on registering
			g.addAirport(f.destination);

			cout << " flight inserted successfully! " << endl;

			tree.savetofile("flights.txt");
			break;
		}

		case 2:
		{
			flight f;
			if (tree.root == nullptr)
			{
				cout << " there are no flights in FMS! first insert flights " << endl;
				break;
			}
			cout << " enter flight id to search: ";
			cin >> f.id;

			node* result = tree.search(f.id);
			if (result != nullptr)
			{
				PrintFlight(result->data);
				cout << endl;
			}
			else
				cout << " flight id do not exsist!!! " << endl;
			break;
		}

		case 3:
		{
			cout << endl;
			showtrees(tree, postponedTree);
			cout << endl;
			break;
		}

		case 4:
		{
			cout << endl;
			if (tree.root == nullptr)
			{
				cout << " there are no flights in FMS to update!!! first insert a flight in FMS " << endl;
				break;
			}
			updateflight(tree, postponedTree, A, heapSize, g);
			cout << endl;
			break;
		}

		case 5:
		{
			cout << endl;
			cout << " POSTPONE MENU: " << endl;
			cout << "1. Postpone a flight " << endl;
			cout << "2. Reactivate a postponed flight " << endl;
			cout << "3. Display postponed flights " << endl;
			cout << "  Enter your choice: ";
			cin >> submenu;

			flight f;

			if (submenu == 1)
			{
				cout << " enter flight id to postpone: ";
				cin >> f.id;
				if (postponedTree.search(f.id) != nullptr)
				{
					cout << " flight " << f.id << " already exsist in postponed flights!!!" << endl;
					break;
				}
				if (findFlight(A, heapSize, f.id) != 0)
				{
					cout << " flight is in the departure queue! clear it from Runway Command first " << endl;
					break;
				}

				node* result = tree.search(f.id);

				if (result == nullptr)
				{
					cout << " flight " << f.id << " not found in active flights " << endl;
				}
				else
				{
					f = result->data;   // first copy it so it would not vanish
					f.departureTime = readTime(" new departure: ");
					cout << endl;
					cout << " new duration in hours: ";
					cin >> f.flightDuration;
					f.arrivalTime = calETA(f.departureTime, f.flightDuration);
					f.status = "Postponed";

					postponedTree.insert(f);
					tree.deleteNode(f.id);
					cout << " flight " << f.id << " postponed. " << endl;
					cout << " New ETA: ";
					PrintTime(f.arrivalTime);
					cout << endl;
					tree.savetofile("flights.txt");
					postponedTree.savetofile("postponed.txt");
					cout << endl;
				}
			}

			else if (submenu == 2)
			{
				if (postponedTree.root == nullptr)
				{
					cout << " there are no postponed flights to reactivate " << endl;
					break;
				}
				cout << " enter flight ID to reactivate: ";
				cin >> f.id;
				if (tree.search(f.id) != nullptr)
				{
					cout << " flight already exsist in active flights!! " << endl;
					break;
				}
				node* result = postponedTree.search(f.id);
				if (result == nullptr)
				{
					cout << " flight " << f.id << " not found in postponed flights." << endl;
				}
				else
				{
					f = result->data;
					f.status = "Scheduled";
					tree.insert(f);

					postponedTree.deleteNode(f.id);
					cout << " flight " << f.id << " is active again." << endl;
					tree.savetofile("flights.txt");
					postponedTree.savetofile("postponed.txt");
				}
			}

			else if (submenu == 3)
			{
				cout << endl;
				cout << " Postponed Flights: " << endl;
				postponedTree.display();
				cout << endl;
			}

			else
			{
				cout << " invalid choice!! " << endl;
			}
			break;
		}

		case 6:
		{
			runwayMenu(tree, postponedTree, A, heapSize, g);
			break;
		}

		case 7:
		{
			networkMenu(tree, g);
			break;
		}

		case 8:
		{
			saveQueue("priorityflights.txt", A, heapSize);
			cout << " Program Finish!! ALLAH HAFIZ!!!" << endl;
			break;
		}

		default:
			cout << " Invalid choice!" << endl;
		}

	} while (choice != 8);

	return 0;
}