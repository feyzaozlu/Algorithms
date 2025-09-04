#include "the2.h"

int get_grouped_char_index(const std::string &str, int position, int group_size, int max_length){
    int index=0;
    int base=27;
    
    for(int i=0; i<group_size; ++i){
        int current_pos = position+i;
        int char_value;
        
        if(current_pos<max_length && current_pos<str.size() && str[current_pos] != ' '){
            char_value = str[current_pos] - 'A' + 1;
        }
        
        else{
            char_value = 0;
        }
        index = index*base+char_value;
    }
    return index;
}

int power(int base, int exponent){
    int result=1;
    
    for(int i=0; i<exponent; ++i){
        result *= base;
    }
    return result;
}

void counting_sort(std::string *arr, int size, int position, long &iterations, bool ascending, int group_size, int max_length){
    int count_size=power(27, group_size);
    int *count=new int[count_size]();
    std::string *output=new std::string[size];

    for(int i=0; i<size; ++i){
        int charIndex=get_grouped_char_index(arr[i], position, group_size, max_length);
        count[charIndex]++;
        iterations++;
    }

    if(ascending){
        for(int i=1; i<count_size; ++i){
            count[i]+=count[i-1];
            iterations++;
        }
    } 
    else{
        for(int i=count_size-2; i>=0; --i){
            count[i]+=count[i+1];
            iterations++;
        }
    }

    for(int i=size-1; i>=0; --i){
        int charIndex = get_grouped_char_index(arr[i], position, group_size, max_length);
        output[count[charIndex]-1] = arr[i];
        count[charIndex]--;
        iterations++;
    }

    for(int i=0; i<size; ++i){
        arr[i]=output[i];
        iterations++;
    }
    delete[] count;
    delete[] output;
}

long multi_digit_string_radix_sort(std::string *arr, const int size, const bool ascending, const int group_size){
    long iterations = 0;
    int max_length = 0;
    
    for(int i=0; i<size; ++i){
        if(arr[i].size() > max_length){
            max_length=arr[i].size();
        }
    }

    for(int i=0; i<size; ++i){
        arr[i].resize(max_length, ' ');
    }

    for(int position=max_length-group_size; position>=0; position-=group_size){
        counting_sort(arr, size, position, iterations, ascending, group_size, max_length);
    }

    int remainder = max_length % group_size;
    
    if(remainder > 0){
        counting_sort(arr, size, 0, iterations, ascending, remainder, max_length);
    }

    for(int i=0; i<size; ++i){
        arr[i].erase(arr[i].find_last_not_of(' ') + 1);
    }
    return iterations;
}
