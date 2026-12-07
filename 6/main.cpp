#include "../common/utils.cpp"
#include <map>
#include <queue>

using IdMap = std::map<std::string, std::vector<std::string>>;

std::vector<std::string> split(std::string s, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}

std::map<std::string, int> findDistances(std::string edge, IdMap& ids) {
    // Recorded distances also keep track of visited vertices.
    std::map<std::string, int> distances;
    // Queue to help with the BFS traversal.
    std::queue<std::string> q;
    // Mark the start vertex as visited.
    distances[edge] = 0;
    // Enqueue the start vertex.
    q.push(edge);

    while (!q.empty()) {
        // point currentVertex at front vertex from the queue.
        std::string currentVertex = q.front();
        // Remove the front vertex from the queue.
        q.pop();

        // Iterate through all the neighbors of the
        // current vertex.
        for (std::string neighbor : ids[currentVertex]) {
            // If the neighbor vertex has not been
            // visited yet.
            if (distances.count(neighbor) == 0) {
                // Mark the neighbor vertex as visited.
                distances[neighbor] = distances.at(currentVertex) + 1;
                // Enqueue the neighbor vertex.
                q.push(neighbor);
            }
        }
    }
    return distances;
}

int main(int argc, char** argv) {
    std::vector<std::string> lights = readFileToStringVector("resources/actual.txt");
    IdMap ids;
    for(std::string light : lights) {
        std::vector<std::string> keySplit =  split(light, "-");
        std::string key = keySplit[0];
        std::vector<std::string> values = split(keySplit[1], ",");
        if(ids.count(key)) {
            for(std::string val : values) {
                ids[key].push_back(val);
            }
        } else {
            ids.insert({key, values});
        }
        for(std::string val : values) {
            if(ids.count(val)) {
                ids[val].push_back(key);
            } else {
                ids.insert({val, {key}});
            }
        }
    }
    // edges have exactly 2 connections `value.size() == 2`
    // middle pieces have exactly 4 connections
    std::vector<std::string> edges;
    IdMap middles;
    for(auto idPair : ids) {
        if (idPair.second.size() == 2) {
            edges.push_back(idPair.first);
        } else if (idPair.second.size() == 4) {
            middles.insert(idPair);
        }
    }

    std::map<std::string, int> c1 = findDistances(edges[0], ids);
    std::map<std::string, int> c2 = findDistances(edges[1], ids);
    std::map<std::string, int> c3 = findDistances(edges[2], ids);
    std::map<std::string, int> c4 = findDistances(edges[3], ids);

    for (const auto& middle : middles) {
        const std::string& id = middle.first;
        if (c1.at(id) == c2.at(id) && c1.at(id) == c3.at(id) && c1.at(id) == c4.at(id)) {
            std::cout << "Part1: " << id << "\n";
        }
    }

    std::vector<std::map<std::string, int>> corners {c1, c2, c3, c4};

    for(auto corner : corners) {
        int distanceTo1 = 77 - corner.at("1");
        int distanceTo2 = 88 - corner.at("2");
        int distanceTo3 = 91 - corner.at("3");

        if (distanceTo1 == distanceTo2 && distanceTo1 == distanceTo3) {
            int distanceTo2026 = corner.at("2026");
            double x = (distanceTo1 + distanceTo2026 + 9) / 2;
            double y = (distanceTo1 + distanceTo2026 - 9) / 2;
            std::cout << "Part2: (" << x << "," << y << ")\n";
        }
    }

    return 0;
}
