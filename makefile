CXXFLAGS = -O2 -std=c++17

main: main.cpp lexer.cpp parser.cpp translator.cpp
	$(CXX) $(CXXFLAGS) -o main main.cpp lexer.cpp parser.cpp translator.cpp
