#!/bin/bash

#This script prints pyramid pattern with center alignment of given number of rows

N=$1
if ! [[ "$N" =~ ^[1-9][0-9]*$ ]]; then
    echo "Invalid input"
    exit 1
fi

num=1
for (( i=1; i<=N; i++ ))
do
    # Print leading spaces
    for (( j=i; j<N; j++ ))
    do
        echo -n "  "
    done
    # Print numbers
    for (( k=1; k<=2*(2*i-1); k++ ))
    do
        if (( k%2 == 1 )); then
            echo -n "$num"
            ((num++))
        else
            echo -n " "
        fi
    done
    echo ""
    num=1
done
