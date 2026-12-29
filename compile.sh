printf '\e[3J'
clear

g++ main.cpp driver.cpp ./io/o.cpp ./io/i.cpp ./interpreter/interpreter.cpp ./memory/memory.cpp ./registers/register.cpp $(pkg-config --cflags --libs sdl3)