# Final Project: Simulating the Hunt

Luca Di Falco 101343977

None

Program simulates a ghost hunt where a ghost roams around a building and leaves clues to its identity.
The goal of the hunters is to discover what kind of ghost it is based on the evidence it leaves in various rooms.
Based on the game Phasmophobia

## Building and Running

- To get rid of any existing files, run "make clean"
- to build and compile, run make
- if you wish to use the tester, run make tester
- to run normally, run ./hunt [path to .bldg file] [path to .crew file] --seed (any number) --watch (if you want to see output as the program runs) --fear (the maximum fear level a hunter can have)
- you should see a log of all the hunters' exit reasons and if any of them solved the case.
- to run the tester, run ./tester [path to building file]. try running also with a high fear value like 1000 and change the seed around to check different scenarios

## Design

I have all the function definitions in defs.h. So, building.c, ghost.c, and hunter.c don't have corresponding header files.

## Questions

1. About how long did the project take you (in hours)?
   Around 25-30 hours. That could totally be inaccurate though
2. What did you find most difficult, frustrating, or confusing?
   The logic behind the hunters moving from room to room and maintaining the breadcrumb trail
3. What did you find most interesting?
   Logging and using the logs to test

## Design Questions

1. How are the connections stored? Although sort of inefficient, the connections are stored in an array of 32 bytes. Each index in an array contains either true or false. If connections[i] is true, that means the room that owns connections[] is connected to the room at index i.

2. Which device does a hunter take, and what does it do when the one it wants isn’t free? Hunters take random devices and they choose whatever equipment is available. If there are no devices available they just wait

3. Does evidence stay in the room once a hunter finds it? No, the corresponding evidence bit for that room is cleared. I figured it would help the hunters avoid wasting too much time finding evidence it already found. 

## Bonus Tasks

None

## Credits

Discussion partner: None
Reused linked list logic from assignment 3 for trail_append() and hunter_append().
Used stackoverflow, google, and youtube and the textbook

## Certification

I/we did not use AI to generate any of the code for this project, and did not give any part of the
specification or provided code to an AI system or post it online (yes/no):

yes
