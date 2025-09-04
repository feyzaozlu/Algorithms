#include "the1.h"

std::pair<int, int> partition(unsigned short *arr, int size, long &swap){
    int i = 1, j = 1, k = size-1;
    unsigned short pivot = arr[0];

    while(j <= k){
        if(arr[j] == pivot){
            j++;
        } 
        else if(arr[j] < pivot){
            std::swap(arr[i], arr[j]);
            i++;
            j++;
            swap++;
        } 
        else{
            std::swap(arr[j], arr[k]);
            k--;
            swap++;
        }
    }
    std::swap(arr[0], arr[i-1]);
    swap++;
    return {i-1, j};
}

void quickSort3Helper(unsigned short *arr, int left, int right, long &swap, int &recursiveCalls){
    if(left < right){
        auto[leftPivot, rightPivot] = partition(arr+left, right-left+1, swap);
        leftPivot += left;
        rightPivot += left;
        recursiveCalls++;
        quickSort3Helper(arr, left, leftPivot-1, swap, recursiveCalls);
        quickSort3Helper(arr, rightPivot, right, swap, recursiveCalls);
    }
}

std::pair<unsigned short, unsigned int> select_k_with_quick_sort3(unsigned short *arr,
                                                                  const unsigned int size,
                                                                  const unsigned int index,
                                                                  long &swap){
    int recursiveCalls = 0;
    quickSort3Helper(arr, 0, size-1, swap, recursiveCalls);
    return std::make_pair(arr[index], recursiveCalls);
}

unsigned short quickSelect3Helper(unsigned short *arr, int left, int right, int k, long &swap, int &recursiveCalls){
    if(left <= right){
        auto[leftPivot, rightPivot] = partition(arr+left, right-left+1, swap);
        leftPivot += left;
        rightPivot += left;
        recursiveCalls++;
        if(k < leftPivot){
            return quickSelect3Helper(arr, left, leftPivot-1, k, swap, recursiveCalls);
        } 
        else if(k >= rightPivot){
            return quickSelect3Helper(arr, rightPivot, right, k, swap, recursiveCalls);
        } 
        else{
            return arr[k];
        }
    }
    return -1;
}

std::pair<unsigned short, unsigned int> quick_select3(unsigned short *arr,
                                                      const unsigned int size,
                                                      const unsigned int index,
                                                      long &swap){
    int recursiveCalls = 0;
    unsigned short result = quickSelect3Helper(arr, 0, size-1, index, swap, recursiveCalls);
    return std::make_pair(result, recursiveCalls);
}
