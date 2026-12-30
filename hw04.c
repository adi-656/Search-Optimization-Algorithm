/*
 * Author: Aditya Sinha
 * office hours 
 * https://claude.ai/share/fa5a6844-c999-476b-8679-9437b94ea38d
 * https://www.tutorialspoint.com/cprogramming/c_pointers_vs_multi_dimensional_arrays.htm
 * https://stackoverflow.com/questions/2093711/passing-an-array-containing-pointers-to-a-function-properly
 * https://stackoverflow.com/questions/9727014/handling-unrolled-loop-remainder
 * piazza
 */


#include <stdio.h>
#include <threads.h>
#include <stddef.h>


typedef struct Args Args;
struct Args{
    int* begin; 
    int* end; 
    int value; 
    int result;

};
int searchArray(int* begin, int* end, int value){
    int sums[] = {0, 0, 0, 0};
    int detected = 0;
    int* ptr = begin;
        for(; (ptr + 16) <= end; ptr += 16){
                sums[0] += (*(ptr) == value) + (*(ptr + 1) == value) + (*(ptr + 2) == value) + (*(ptr + 3) == value); 

                sums[1] += (*(ptr + 4) == value) + (*(ptr + 5) == value) + (*(ptr + 6) == value) + (*(ptr + 7) == value);

                sums[2] += (*(ptr + 8) == value) + (*(ptr + 9) == value) + (*(ptr + 10) == value) + (*(ptr + 11) == value);

                sums[3] += (*(ptr + 12) == value) + (*(ptr + 13) == value) + (*(ptr + 14) == value) + (*(ptr + 15) == value);

            }
            for(; ptr < end; ptr++){
                    sums[0] += (*(ptr) == value);
            }
            detected += sums[0] + sums[1] + sums[2] + sums[3];
            return detected;
        }

void* searchArrayThread(void* void_args){
    Args* args = (Args*)void_args;
    int* begin = args->begin;
    int* end = args->end;
    int value = args->value;
    int result =  searchArray(begin, end, value);
    args->result = result;
}

int count(int** matrix, size_t rows, size_t columns, int value) {
    int size = rows * columns;
    int* begin = (int*) &matrix[0][0];
    thrd_t threads[5];
    Args args[5];

    if(size <= 100000){
        int* end = begin + size;
        return searchArray(begin, end, value);
    }
    else{
    int* end = (begin + (size/5));
    int* end2 = (begin + ((2 * size)/5));
    int* end3 = (begin + ((3*size)/5));
    int* end4 = (begin + ((4*size)/5));
    int* end5 = begin + size;


    for(int i = 0; i < 5; i++){
       
        args[i].value = value;
        args[i].result = 0;
        
        if(i == 0){ //Thread 1 (0)
             args[i].begin = begin;
             args[i].end = end;
          //   printf("thread %i started running!", i);
            int result = thrd_create(&threads[i], (thrd_start_t) searchArrayThread, &args[i]);
        }
        if(i == 1){
                //Thread 2 (1)
                args[i].begin = end;
                args[i].end = end2;
                int resultTwo = thrd_create(&threads[i], (thrd_start_t) searchArrayThread, &args[i]);
        }
        if(i == 2){
            args[i].begin = end2; //Thread 3 (2)
            args[i].end = end3;
            int resultThree = thrd_create(&threads[i], (thrd_start_t) searchArrayThread, &args[i]);
        }         
       if(i == 3){
                //Thread 4 (3)
                args[i].begin = end3; 
                args[i].end = end4;
                int resultFour = thrd_create(&threads[i], (thrd_start_t) searchArrayThread, &args[i]);
       }
        if(i == 4){
            //Thread 5 (4)
                args[i].begin = end4; 
                args[i].end = end5;
                int resultFive = thrd_create(&threads[i], (thrd_start_t) searchArrayThread, &args[i]);
        }              
        } 

    }

    int sum = 0;
    for(int p = 0; p < 5; p++){
        int res = thrd_join(threads[p], NULL);
        sum += args[p].result;
    }
      return sum; 
    }  

    
    

