#include "the5.h"

void tarjan_scc(int node, const std::vector<std::vector<bool>> &dependencies,
                std::vector<int> &ids, std::vector<int> &low,
                std::vector<bool> &on_stack, std::vector<int> &stack,
                std::vector<std::vector<int>> &work_packages, int &id){
    
    ids[node] = low[node] = id++;
    stack.push_back(node);
    on_stack[node] = true;

    for(size_t i=0; i<dependencies.size(); ++i){
        if(dependencies[node][i]){
            if(ids[i] == -1){
                tarjan_scc(i, dependencies, ids, low, on_stack, stack, work_packages, id);
                low[node] = std::min(low[node], low[i]);
            } 
            else if(on_stack[i]){
                low[node] = std::min(low[node], ids[i]);
            }
        }
    }

    if(ids[node] == low[node]){
        std::vector<int> scc;
        while(true){
            int current = stack.back();
            stack.pop_back();
            on_stack[current] = false;
            scc.push_back(current);
            if(current == node){
                break;
            }
        }
        work_packages.push_back(scc);
    }
}

void bubble_sort(std::vector<int> &vec){
    for(size_t i=0; i<vec.size(); ++i){
        for(size_t j=0; j<vec.size()-i-1; ++j){
            if(vec[j] > vec[j+1]){
                std::swap(vec[j], vec[j+1]);
            }
        }
    }
}

void bubble_sort_work_packages(std::vector<std::vector<int>> &work_packages){
    for(size_t i=0; i<work_packages.size(); ++i){
        for(size_t j=0; j<work_packages.size()-i-1; ++j){
            if(work_packages[j][0] > work_packages[j+1][0]){
                std::swap(work_packages[j], work_packages[j+1]);
            }
        }
    }
}

void insert_sorted(std::vector<int> &vec, int value){
    auto it = vec.begin();
    while (it != vec.end() && *it < value){
        ++it;
    }
    vec.insert(it, value);
}

std::vector< std::vector<int> > find_work_order(const std::vector< std::vector<bool> > &dependencies){
    int n = dependencies.size();
    std::vector<int> ids(n, -1); 
    std::vector<int> low(n, 0);  
    std::vector<bool> on_stack(n, false);
    std::vector<int> stack;
    std::vector<std::vector<int>> work_packages;
    int id = 0;

    for(int i=0; i<n; ++i){
        if(ids[i] == -1){
            tarjan_scc(i, dependencies, ids, low, on_stack, stack, work_packages, id);
        }
    }

    for(auto& package : work_packages){
        bubble_sort(package);
    }

    bubble_sort_work_packages(work_packages);

    std::vector<int> package_id(n, -1);
    for(size_t i=0; i<work_packages.size(); ++i){
        for(int item : work_packages[i]){
            package_id[item]=i;
        }
    }

    std::vector<std::vector<int>> adjacency(work_packages.size());
    std::vector<int> in_degree(work_packages.size(), 0);

    for(int i=0; i<n; ++i){
        for(int j=0; j<n; ++j){
            if(dependencies[i][j] && package_id[i] != package_id[j]){
                adjacency[package_id[i]].push_back(package_id[j]);
                in_degree[package_id[j]]++;
            }
        }
    }

    std::vector<int> topo_queue;
    for(size_t i=0; i<in_degree.size(); ++i){
        if(in_degree[i]==0){
            insert_sorted(topo_queue, i);
        }
    }
    
    std::vector< std::vector<int> > work_order;
    while(!topo_queue.empty()){
        int current = topo_queue.front();
        topo_queue.erase(topo_queue.begin());
        work_order.push_back(work_packages[current]);
        for(int neighbor : adjacency[current]){
            if(--in_degree[neighbor]==0){
                insert_sorted(topo_queue, neighbor);
            }
        }
    }
    return work_order;
}