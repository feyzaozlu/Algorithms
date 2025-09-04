#include "the7.h"

bool has_cycle(int node, const std::vector<std::vector<std::pair<int, int>>>& graph, std::vector<bool>& visited, std::vector<bool>& cycle_stack){
    visited[node] = true;
    cycle_stack[node] = true;

    for(int i=0; i<graph[node].size(); i++){
        int next_node = graph[node][i].first;
        if(!visited[next_node] && has_cycle(next_node, graph, visited, cycle_stack))
            return true;
        else if(cycle_stack[next_node])
            return true;
    }
    
    cycle_stack[node] = false;
    return false;
}

void topological_sort(int node, const std::vector<std::vector<std::pair<int, int>>>& graph, std::vector<bool>& visited, std::stack<int>& stack){
    visited[node] = true;

    for(int i=0; i<graph[node].size(); i++){
        int next_node = graph[node][i].first;
        if(!visited[next_node])
            topological_sort(next_node, graph, visited, stack);
    }
    
    stack.push(node);
}

void dfs(int current_node, int destination_node, const std::vector<std::vector<std::pair<int, int>>>& graph, std::vector<int>& current_path, std::vector<int>& best_path, long& max_length, long current_length){
    if(current_node == destination_node){
        if(current_length > max_length){
            max_length = current_length;
            best_path = current_path;
        }
        return;
    }
    
    for(int i=0; i<graph[current_node].size(); i++){
        int next_node = graph[current_node][i].first;
        int weight = graph[current_node][i].second;
        if(std::find(current_path.begin(), current_path.end(), next_node) == current_path.end()){
            current_path.push_back(next_node);
            dfs(next_node, destination_node, graph, current_path, best_path, max_length, current_length + weight);
            current_path.pop_back();
        }
    }
}

std::vector<int> find_longest_path(const std::vector<std::vector<std::pair<int, int> > >& graph,
                                                   int starting_node,
                                                   int destination_node,
                                                   long& length_of_longest_path){
    int n = graph.size();
    std::vector<bool> visited(n, false);
    std::vector<bool> cycle_stack(n, false);
    bool isDAG = true;
    
    for(int i=0; i<n; i++){
        if(!visited[i]){
            if(has_cycle(i, graph, visited, cycle_stack)){
                isDAG = false;
                break;
            }
        }
    }

    if(isDAG){
        std::stack<int> topological_stack;
        std::fill(visited.begin(), visited.end(), false);
        
        for(int i=0; i<n; i++){
            if(!visited[i])
                topological_sort(i, graph, visited, topological_stack);
        }

        std::vector<long> distances(n, -1);
        distances[starting_node] = 0;
        std::vector<int> previous_node(n, -1);

        while(!topological_stack.empty()){
            int u = topological_stack.top();
            topological_stack.pop();

            if(distances[u] != -1){
                for(int i=0; i<graph[u].size(); i++){
                    int v = graph[u][i].first;
                    int weight = graph[u][i].second;
                    if(distances[u] + weight > distances[v]){
                        distances[v] = distances[u] + weight;
                        previous_node[v] = u;
                    }
                }
            }
        }

        length_of_longest_path = distances[destination_node];
        std::vector<int> path;
        
        for(int v=destination_node; v!=-1; v=previous_node[v])
            path.push_back(v);
        std::reverse(path.begin(), path.end());

        return path;
    } 
    
    else{
        length_of_longest_path = 0;
        std::vector<int> current_path, best_path;
        current_path.push_back(starting_node);
        dfs(starting_node, destination_node, graph, current_path, best_path, length_of_longest_path, 0);
        return best_path;
    }
}