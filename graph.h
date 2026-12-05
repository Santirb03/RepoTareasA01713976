#ifndef GRAPH_H
#define GRAPH_H

#include <algorithm>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Graph {
public:
    void loadGraphList(const std::string& input, int vertices) {
        const auto edges = parseEdges(input, vertices);
        std::vector<std::vector<int>> list(vertices);

        for (const auto& edge : edges) {
            list[edge.from].push_back(edge.to);
            list[edge.to].push_back(edge.from);
        }

        for (auto& neighbors : list) {
            std::sort(neighbors.begin(), neighbors.end());
            neighbors.erase(std::unique(neighbors.begin(), neighbors.end()),
                            neighbors.end());
        }

        adjList.swap(list);
    }

    void loadGraphMat(const std::string& input, int rows, int columns) {
        const auto edges = parseEdges(input, std::min(rows, columns));
        std::vector<std::vector<int>> matrix(rows, std::vector<int>(columns, 0));

        for (const auto& edge : edges) {
            matrix[edge.from][edge.to] = 1;
            matrix[edge.to][edge.from] = 1;
        }

        adjMat.swap(matrix);
    }

    std::string printAdjList() const {
        std::ostringstream output;
        for (std::size_t vertex = 0; vertex < adjList.size(); ++vertex) {
            output << "vertex " << vertex << " : ";
            for (int neighbor : adjList[vertex]) {
                output << neighbor << ' ';
            }
        }
        return output.str();
    }

    std::string printAdjMat() const {
        std::ostringstream output;
        for (const auto& row : adjMat) {
            for (int value : row) {
                output << value << ' ';
            }
        }
        return output.str();
    }

    std::string DFS(int start, int goal) const {
        std::vector<int> order;
        std::vector<int> path;
        if (validVertex(start) && validVertex(goal)) {
            std::vector<bool> seen(adjList.size(), false);
            visitDFS(start, goal, seen, order, path);
        }
        return formatSearch(order, path);
    }

    std::string BFS(int start, int goal) const {
        if (!validVertex(start) || !validVertex(goal)) {
            return formatSearch({}, {});
        }

        std::vector<bool> seen(adjList.size(), false);
        std::vector<int> parent(adjList.size(), -1);
        std::vector<int> order;
        std::queue<int> pending;

        pending.push(start);
        seen[start] = true;

        while (!pending.empty()) {
            const int vertex = pending.front();
            pending.pop();
            order.push_back(vertex);

            if (vertex == goal) {
                std::vector<int> path;
                for (int current = goal; current != -1; current = parent[current]) {
                    path.push_back(current);
                }
                std::reverse(path.begin(), path.end());
                return formatSearch(order, path);
            }

            for (int neighbor : adjList[vertex]) {
                if (!seen[neighbor]) {
                    seen[neighbor] = true;
                    parent[neighbor] = vertex;
                    pending.push(neighbor);
                }
            }
        }
        return formatSearch(order, {});
    }

private:
    struct Edge {
        int from;
        int to;
    };

    std::vector<std::vector<int>> adjList;
    std::vector<std::vector<int>> adjMat;

    static std::vector<Edge> parseEdges(const std::string& input, int vertices) {
        if (vertices < 0) {
            throw std::invalid_argument("El numero de vertices debe ser positivo o cero");
        }

        std::istringstream stream(input);
        std::vector<Edge> edges;
        char open, comma, close;
        Edge edge;

        while (stream >> open) {
            if (open != '(' || !(stream >> edge.from >> comma >> edge.to >> close)
                || comma != ',' || close != ')') {
                throw std::invalid_argument("Formato de arista invalido");
            }
            if (edge.from < 0 || edge.from >= vertices ||
                edge.to < 0 || edge.to >= vertices) {
                throw std::out_of_range("Vertice fuera del grafo");
            }
            edges.push_back(edge);
        }
        return edges;
    }

    bool validVertex(int vertex) const {
        return vertex >= 0 && static_cast<std::size_t>(vertex) < adjList.size();
    }

    bool visitDFS(int vertex, int goal, std::vector<bool>& seen,
                  std::vector<int>& order, std::vector<int>& path) const {
        seen[vertex] = true;
        order.push_back(vertex);
        path.push_back(vertex);

        if (vertex == goal) {
            return true;
        }

        for (int neighbor : adjList[vertex]) {
            if (!seen[neighbor] && visitDFS(neighbor, goal, seen, order, path)) {
                return true;
            }
        }
        path.pop_back();
        return false;
    }

    static std::string formatSearch(const std::vector<int>& order,
                                    const std::vector<int>& path) {
        std::ostringstream output;
        output << "visited:";
        for (int vertex : order) {
            output << ' ' << vertex;
        }
        output << " path:";
        for (int vertex : path) {
            output << ' ' << vertex;
        }
        return output.str();
    }
};

#endif
