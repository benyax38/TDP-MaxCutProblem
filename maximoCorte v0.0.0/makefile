# ===============================
# Compilador y flags
# ===============================
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# ===============================
# Ejecutables
# ===============================
TARGET        = maxcut
FR_TEST       = filereader_test
GRAPH_TEST    = graph_test
BOS_TEST      = breakoutsearch_test
ONEFLIP_TEST  = oneflip_test
SCATTER_TEST  = scattersearch_test
HYBRID_TEST   = hybrid_test

# ===============================
# Archivos fuente (programa principal)
# ===============================
SRC = main.cpp \
      FileReader.cpp \
      Graph.cpp \
      BreakOutSearchSolver.cpp \
      HybridMaxCutSolver.cpp \
      OneFlipSolver.cpp \
      ScatterSearchSolver.cpp

# ===============================
# Archivos fuente (tests)
# ===============================
FR_TEST_SRC = FileReaderTest.cpp FileReader.cpp

GRAPH_TEST_SRC = GraphTest.cpp Graph.cpp

BOS_TEST_SRC = BreakOutSearchSolverTest.cpp \
               BreakOutSearchSolver.cpp \
               Graph.cpp

ONEFLIP_TEST_SRC = OneFlipSolverTest.cpp \
                   OneFlipSolver.cpp \
                   Graph.cpp

SCATTER_TEST_SRC = ScatterSearchSolverTest.cpp \
                   ScatterSearchSolver.cpp \
                   OneFlipSolver.cpp \
                   Graph.cpp

HYBRID_TEST_SRC = HybridMaxCutSolverTest.cpp \
                  HybridMaxCutSolver.cpp \
                  BreakOutSearchSolver.cpp \
                  ScatterSearchSolver.cpp \
                  OneFlipSolver.cpp \
                  Graph.cpp

# ===============================
# Objetos
# ===============================
OBJ = $(SRC:.cpp=.o)

FR_TEST_OBJ      = $(FR_TEST_SRC:.cpp=.o)
GRAPH_TEST_OBJ   = $(GRAPH_TEST_SRC:.cpp=.o)
BOS_TEST_OBJ     = $(BOS_TEST_SRC:.cpp=.o)
ONEFLIP_TEST_OBJ = $(ONEFLIP_TEST_SRC:.cpp=.o)
SCATTER_TEST_OBJ = $(SCATTER_TEST_SRC:.cpp=.o)
HYBRID_TEST_OBJ  = $(HYBRID_TEST_SRC:.cpp=.o)

# ===============================
# Reglas principales
# ===============================
all: $(TARGET)

# ===============================
# Construcción de ejecutables
# ===============================
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

filereader_test: $(FR_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(FR_TEST) $(FR_TEST_OBJ)

graph_test: $(GRAPH_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(GRAPH_TEST) $(GRAPH_TEST_OBJ)

breakoutsearch_test: $(BOS_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(BOS_TEST) $(BOS_TEST_OBJ)

oneflip_test: $(ONEFLIP_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(ONEFLIP_TEST) $(ONEFLIP_TEST_OBJ)

scattersearch_test: $(SCATTER_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(SCATTER_TEST) $(SCATTER_TEST_OBJ)

hybrid_test: $(HYBRID_TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $(HYBRID_TEST) $(HYBRID_TEST_OBJ)

# ===============================
# Compilación de .cpp a .o
# ===============================
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ===============================
# Limpieza
# ===============================
clean:
	rm -f $(OBJ) \
	      $(FR_TEST_OBJ) \
	      $(GRAPH_TEST_OBJ) \
	      $(BOS_TEST_OBJ) \
	      $(ONEFLIP_TEST_OBJ) \
	      $(SCATTER_TEST_OBJ) \
	      $(HYBRID_TEST_OBJ) \
	      $(TARGET) \
	      $(FR_TEST) \
	      $(GRAPH_TEST) \
	      $(BOS_TEST) \
	      $(ONEFLIP_TEST) \
	      $(SCATTER_TEST) \
	      $(HYBRID_TEST)

rebuild: clean all