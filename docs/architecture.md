# Architecture decisions

## 1. Scope and requirements

Manage named shapes in memory; calculate area and perimeter, maintain centers, and support independent copies, deletion, merging and filtered totals. No database, GUI, network service or concurrent access is needed for this project.

## 2. Ownership and polymorphic copying

Originally, the collection managed a raw pointer array and selected copy constructors using `dynamic_cast`. Its copy and merge paths checked `Quad` without preserving `Square`, causing object slicing. It also lacked a safe assignment operator. Each concrete shape now implements `clone()`, returning a `unique_ptr<Shape>`. A vector owns the clones. Adding and copying duplicate values, not ownership of the caller's pointer. Subscript pointers are borrowed; callers must not delete them or use them after the relevant object is removed or the collection is destroyed/reassigned.

Alternatives: retain raw pointers (more manual cleanup) or share objects with `shared_ptr` (changes independent-copy semantics). Unique ownership best matches the existing requirements.

## 3. Separate aggregate logic

Shape classes compute their own metrics, the collection owns objects, and `ShapeStatistics` computes totals with optional predicates. Legacy convenience methods delegate. The general aggregation algorithm is independent of concrete types; only the two named compatibility filters know Circle and Square. A separate persistence component could be introduced later without embedding storage in the shape classes.

## 4. Error policy and compatibility

Null names and addition pointers, non-finite/negative dimensions, and unequal square sides raise `invalid_argument`. Invalid removal indices raise `out_of_range`; invalid access returns null for compatibility. Metric and aggregate overflow raise `overflow_error`. Zero dimensions and truncation of nonnegative values are retained because the original assignment relies on them. `Quad` uses the academic area model rather than claiming a valid area for every general quadrilateral. The original API has some intentionally retained conventions, such as `getName()` returning a borrowed C string and integer metrics.

## 5. Verification and future work

The original test is kept as regression coverage with safer stack-owned inputs. New tests fail via nonzero exit status and cover validation, copy semantics, extensibility and lifetimes. CMake/CTest provide reproducible setup without an external test library. A GitHub Actions workflow is included but requires publication to execute remotely.

Remaining limitations: single-threaded live-object counter, unchecked coordinate arithmetic, and legacy inheritance/model semantics. Future improvements are listed in the README. No artificial service layer or database was added.
