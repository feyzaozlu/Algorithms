#include "the3.h"
int find_min_cost(const std::vector<std::vector<int>>& costs, int N){
    std::vector<std::vector<int>> dp(N - 1, std::vector<int>(6, 1e9));
    
    for(int j=0; j<6; ++j){
        dp[0][j] = costs[0][j];
    }
    
    for(int i=1; i<N-1; ++i){
        for(int j=0; j<6; ++j){
            if (j == 0){
                dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][0]);
                for(int k=2; k<6; ++k){
                    dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                }
            }
            
            else if (j == 1){ 
                dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][1]);
                for(int k=0; k<6; ++k){
                    if(k != 0){ 
                        dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                    }
                }
            }
            
            else if (j == 2){
                for(int k=0; k<6; ++k){
                    if(k != 2 && k != 3){ 
                        dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                    }
                }
            }
            
            else if (j == 3){
                for(int k=0; k<6; ++k){
                    if(k != 2 && k != 3){ 
                        dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                    }
                }
            }
            
            else if (j == 4){ 
                for(int k=0; k<6; ++k){
                    if(k != 4 && k != 5){ 
                        dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                    }
                }
            }
            
            else if (j == 5){ 
                for(int k=0; k<6; ++k){
                    if(k != 4 && k != 5){
                        dp[i][j] = std::min(dp[i][j], costs[i][j] + dp[i - 1][k]);
                    }
                }
            }
        }
    }
    
    int min_cost = 1e9;
    for(int j=0; j<6; ++j){
        min_cost = std::min(min_cost, dp[N - 2][j]);
    }

    return min_cost;
}