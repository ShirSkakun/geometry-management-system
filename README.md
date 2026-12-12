# Geometry Management System

A C++17 library and console demonstration for managing geometric shapes using object-oriented design, polymorphism, and automatic resource management. It evolves an academic inheritance assignment into a small, maintainable software project.

## Features

- Create circles, squares and academic-model quadrilaterals; store names and center coordinates.
- Calculate integer areas and perimeters and aggregate them across heterogeneous collections.
- Add, remove, index, copy and merge collections while preserving each shape's concrete type.
- Filter statistics by type or a custom predicate.
- Validate dimensions, null inputs and removal indices.

## Technology and setup

Requirements: a C++17 compiler (GCC, Clang or MSVC), CMake 3.16 or newer, and Git if cloning the repository. No third-party dependencies are required.

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run the example on Linux/macOS:

```sh
./build/geometry_demo
```

On Windows with the default Visual Studio multi-configuration generator, run from PowerShell:

```powershell
.\build\Release\geometry_demo.exe
```

For single-configuration Windows generators the executable is typically `build\geometry_demo.exe`.

Expected demonstration output:

```text
Circle A: area=28, perimeter=18
Square B: area=4, perimeter=8
Total area: 32
```

## Usage

```cpp
#include "Circle.h"
#include "ShapeCollection.h"

Circle circle(3, "Example");
ShapeCollection shapes;
shapes.addShape(&circle);  // stores an independent polymorphic copy
int area = shapes.totalArea(); // 28
```

## Architecture

```mermaid
classDiagram
    Shape <|-- Circle
    Shape <|-- Quad
    Quad <|-- Square
    Shape *-- Point : center
    ShapeCollection *-- Shape : owns clones
    ShapeStatistics ..> ShapeCollection : reads
    ShapeStatistics ..> Shape : virtual metrics
    ShapeStatistics ..> Circle : legacy filter
    ShapeStatistics ..> Square : legacy filter
    ShapeCollection ..> ShapeStatistics : compatibility facade
    class Shape {
        <<abstract>>
        +clone() unique_ptr
        +calcArea() int
        +calcPerimeter() int
    }
    class ShapeCollection {
        +addShape(shape)
        +removeShape(index)
    }
    class ShapeStatistics {
        +totalArea(collection, filter) int
        +totalPerimeter(collection, filter) int
    }
```

| Directory | Purpose |
|---|---|
| `include/` | Public class declarations and the legacy `allShapes` alias |
| `src/` | Implementations and private dimension validation |
| `tests/` | Academic regression and six automated test groups |
| `examples/` | Runnable example |
| `docs/` | Architecture decisions, limitations and roadmap |
| `.github/workflows/` | Automated build/test configuration |

### Design decisions

- **Single Responsibility:** geometric calculations belong to shapes; collection ownership belongs to `ShapeCollection`; aggregate logic belongs to `ShapeStatistics`. Existing aggregate methods delegate for compatibility.
- **Open/Closed:** a new shape implements `Shape` and its virtual `clone`; the collection needs no new type-specific copying branches. Custom statistics predicates allow new filters without modifying the aggregation algorithm.
- **Dependency Inversion:** collection ownership and copying depend on the abstract `Shape` contract. The legacy named statistics filters deliberately retain knowledge of Circle and Square.
- **RAII:** `std::vector<std::unique_ptr<Shape>>` and `std::string` replace manually owned arrays and character buffers. Copy operations produce independent objects; copy assignment uses copy-and-swap.
- **Compatibility:** the `allShapes` alias and original integer metric semantics preserve the central academic use cases. Invalid addition and removal now throw; invalid subscript still returns `nullptr`.

The original copy constructor and merge converted squares to `Quad`, losing their dynamic type. Virtual cloning fixes this regression and makes extension possible. See [architecture decisions](docs/architecture.md) for details and tradeoffs.

## Automated tests

The CTest command above runs seven test groups:

| Group | Coverage |
|---|---|
| academic_regression | Original expected behavior; printed error messages fail CTest |
| point | Arithmetic and increment operators |
| geometry | Areas, perimeters, shifts and names |
| copy | Dynamic type preservation, deep copy, assignment and self-assignment |
| collection | Add/remove, filters, indexing and extension with a new test shape |
| validation | Invalid dimensions, names, indices, null pointers and metric overflow |
| lifetime | Object lifetime and live-shape counter |

The release build and all seven groups were verified locally using GCC 14.2. The GitHub Actions workflow is configured to run on pushes and pull requests; hosted runs must be checked after publication.

## Scope and roadmap

This is an in-memory geometry library, not a CAD application. The inherited `Quad` model uses `up * right` as its academic area rule; it is not a general quadrilateral area formula. Integer metrics truncate nonnegative fractional results, matching the original tests. Zero dimensions remain valid for backward compatibility. The point operations assume coordinates and arithmetic fit in `int`; the library is single-threaded.

Future improvements: support mathematically general polygons, add checked coordinate arithmetic, add serialization behind a separate interface, and expand platform/sanitizer coverage. These are intentionally outside the current submission scope.

## Origin

Based on an academic C++ OOP assignment. Refactoring, tests and documentation were prepared with AI assistance; the Git history records the preparation steps. Review the changes and applicable course rules before submission.
