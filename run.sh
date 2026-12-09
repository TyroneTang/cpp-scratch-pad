#!/bin/bash

docker build --network=host \
             --target base \
             --tag localhost/cpp-scratchpad:latest \
             --file Dockerfile .