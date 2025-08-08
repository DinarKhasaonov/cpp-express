#include <iostream>
#include <map>
#include <set>
#include <cmath>
#include <string>

using namespace std;

class RouteManager {
public:
    void AddRoute(int start, int finish) {
        reachable_stations_[start].insert(finish);
        reachable_stations_[finish].insert(start);
    }

    int FindNearestFinish(int start, int finish) const {
        if (reachable_stations_.count(start) == 0) {
            return abs(start - finish);
        }

        const set<int>& stations = reachable_stations_.at(start);
        auto it = stations.lower_bound(finish);

        int result = abs(finish - start);
        if (it != stations.end()) {
            result = min(result, abs(finish - *it));
        }
        if (it != stations.begin()) {
            result = min(result, abs(finish - *prev(it)));
        }

        return result;
    }

private:
    map<int, set<int>> reachable_stations_;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    RouteManager routes;

    int query_count;
    cin >> query_count;

    for (int query_id = 0; query_id < query_count; ++query_id) {
        string query_type;
        int start, finish;
        cin >> query_type >> start >> finish;

        if (query_type == "ADD") {
            routes.AddRoute(start, finish);
        } else if (query_type == "GO") {
            cout << routes.FindNearestFinish(start, finish) << '\n';
        }
    }
}
