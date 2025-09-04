#include "the6.h"
// do not add extra libraries here

std::vector< std::vector<float> > get_friendship_scores(const std::vector< std::vector< std::pair<int, int> > >& network){
    int n = network.size();
    std::vector<std::vector<float>> scores(n, std::vector<float>(n, -1));
    const float INF = std::numeric_limits<float>::infinity();

    auto calculate_all_shortest_paths = [&]() {
        std::vector<std::vector<float>> dist(n, std::vector<float>(n, INF));

        for(int i=0; i<n; ++i){
            dist[i][i] = INF;
            for(const auto& edge : network[i]){
                int v = edge.first;
                int weight = edge.second;
                dist[i][v] = weight;
            }
        }

        for(int k=0; k<n; ++k){
            for(int i=0; i<n; ++i){
                for(int j=0; j<n; ++j){
                    if(dist[i][k] < INF && dist[k][j] < INF){
                        if(dist[i][j] > dist[i][k] + dist[k][j]){
                            dist[i][j] = dist[i][k] + dist[k][j];
                        }
                    }
                }
            }
        }
        return dist;
    };

    std::vector<std::vector<float>> shortest_paths = calculate_all_shortest_paths();

    std::vector<float> SP1(n, INF);
    for(int i=0; i<n; ++i){
        for(int j=0; j<n; ++j){
            if(shortest_paths[i][j]<INF){
                if(SP1[i] > shortest_paths[i][j]){
                    SP1[i] = shortest_paths[i][j];
                }
            }
        }
    }

    for(int n1=0; n1<n; ++n1){
        for(int n2=0; n2<n; ++n2){
            float SP2_n1_n2 = shortest_paths[n1][n2];
            float SP2_n2_n1 = shortest_paths[n2][n1];

            if(SP2_n1_n2 == INF && SP2_n2_n1 == INF){
                scores[n1][n2] = -1;
            } 
            else if(SP2_n1_n2 == INF || SP2_n2_n1 == INF){
                scores[n1][n2] = 0;
            } 
            else{
                scores[n1][n2] = (SP1[n1] / SP2_n1_n2) * (SP1[n2] / SP2_n2_n1);
            }
        }
    }
    return scores;
}


