#!/bin/bash

# This script gives success and failures of user login attempts

cat logs/day* |grep -E "User .* logged in|User .* failed login" | awk '{
    if ($4  == "Aaditya") {
        user = "Aaditya"
    } else if ($4 == "Rohan") {
        user = "Rohan"
    } else if ($4 == "Sneha") {
        user = "Sneha"
    }
    if ($5 == "logged") {
        success[user]++
    } else if ($5 == "failed") {
        fail[user]++
    }
} END {
    for (u in success) {
        printf "%-10s: %d success, %d fail\n", u, success[u], fail[u]+0
    }
    for (u in fail) {
        if (!(u in success)) {
            printf "%-10s: %d success, %d fail\n", u, 0, fail[u]
        }
    }
}' | sort
        