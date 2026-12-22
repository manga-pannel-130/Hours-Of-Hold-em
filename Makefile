CXXFLAGS += -I. -std=c++17 -Wall -Wextra -O2
CORE = Evaluator.cpp CardGenerator.cpp Shuffler.cpp csprng.cpp
HEADERS = Poker.h Evaluator.h Game.h
PokerMaster: main.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp $(CORE) -o $@ $(shell pkg-config --cflags --libs sdl2 cairo)
.PHONY: test run
test: PokerMaster
	$(CXX) $(CXXFLAGS) tests/hands.cpp $(CORE) -o tests/check
	./tests/check
	SDL_VIDEODRIVER=dummy ./PokerMaster --test
run: PokerMaster
	./PokerMaster
