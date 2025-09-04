#include "the4.h"


#define MAX_DIM 601
#define INT_MAX 2147483647

unsigned int minimize_wasted_area(const unsigned short cake_width,
                                  const unsigned short cake_height,
                                  bool **perfect_cuts) {
    unsigned int dp[MAX_DIM][MAX_DIM];

    for(unsigned short w=0; w<=cake_width; ++w){
        for(unsigned short h=0; h<=cake_height; ++h){
            dp[w][h] = INT_MAX;
        }
    }

    dp[0][0] = 0; 

    for(unsigned short w=1; w<=cake_width; ++w){
        for(unsigned short h=1; h<=cake_height; ++h){
            if(perfect_cuts[w][h]){
                dp[w][h] = 0;
            } 
            else{
                for(unsigned short cut_w=1; cut_w<w; ++cut_w){
                    dp[w][h] = (dp[w][h] < dp[cut_w][h] + dp[w - cut_w][h]) ? dp[w][h] : dp[cut_w][h] + dp[w - cut_w][h];
                }

                for(unsigned short cut_h=1; cut_h<h; ++cut_h){
                    dp[w][h] = (dp[w][h] < dp[w][cut_h] + dp[w][h - cut_h]) ? dp[w][h] : dp[w][cut_h] + dp[w][h - cut_h];
                }
                dp[w][h] = (dp[w][h] < w * h) ? dp[w][h] : w * h;
            }
        }
    }
    return dp[cake_width][cake_height];
}

unsigned int alice_cutting_cake(const unsigned short cake_width,
                                const unsigned short cake_height,
                                bool **perfect_cuts) {
    return minimize_wasted_area(cake_width, cake_height, perfect_cuts);
}