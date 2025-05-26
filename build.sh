#!/bin/sh
# Create dynamic library then link it
# g++ -fPIC -shared -c  glad/src/glad.c -I glad/include/ -o libglad.so
# g++ main.cpp -lglfw -L. -lglad -I glad/include/ -o mainD

# Compile glad and main together
g++ -g src/*.cpp glad/src/glad.c -lGL -lglfw -I glad/include/ -I headers -I headers/glm -I headers/glm/gtx -I headers/glm/gtc -o main
