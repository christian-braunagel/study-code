# Doxygen – Live Coding Introduction

**Estimated duration:** 25–35 minutes

**Learning objectives:** Understand how to document source code using Doxygen, generate documentation locally, configure documentation generation and integrate Doxygen into a GitLab CI/CD pipeline.

## Step 1 – Installation

Go to the [Doxygen download page](https://www.doxygen.nl/download.html) and install the latest version for your operating system. 

Optionally install Graphviz; a separate tool that is used by Doxygen for generating diagrams.

Ubuntu/Debian:
```bash
sudo apt install doxygen graphviz
```

macOS (Homebrew):
```bash
brew install doxygen graphviz
```

Windows: Download and install Doxygen and Graphviz from
- [Doxygen download page](https://www.doxygen.nl/download.html)
- [Graphviz download page](https://graphviz.org/download/)

or use winget:

```powershell
winget install DimitriVanHeesch.Doxygen
winget install Graphviz.Graphviz
```


```bash
doxygen --version
dot -V
```

- **Doxygen:** Extracts information from source code and generates documentation.
- **Graphviz:** Generates graphical representations of software structures and dependencies. Optional for basic documentation.

## Step 2 – Create a simple C++ project

```text
doxygen-demo/
└── src/
    ├── main.cpp
    ├── calculator.cpp
    └── calculator.h
```

### calculator.h

```cpp
#ifndef CALCULATOR_H
#define CALCULATOR_H

class Calculator
{
public:
    int add(int a, int b);
    int subtract(int a, int b);
};

#endif
```

### calculator.cpp

```cpp
#include "calculator.h"

int Calculator::add(int a, int b)
{
    return a + b;
}

int Calculator::subtract(int a, int b)
{
    return a - b;
}
```

### main.cpp

```cpp
#include <iostream>
#include "calculator.h"

int main()
{
    Calculator calc;
    std::cout << calc.add(5, 3) << std::endl;
    std::cout << calc.subtract(5, 3) << std::endl;
    return 0;
}
```

Optionally compile and execute:

```bash
g++ src/main.cpp src/calculator.cpp -o calculator
```

Linux/macOS:

```bash
./calculator
```

Windows:

```powershell
.\calculator.exe
```

Doxygen does not require the software to be compiled.

## Step 3 – Add Doxygen comments

Modify `calculator.h`:

```cpp
#ifndef CALCULATOR_H
#define CALCULATOR_H

/**
 * @brief Performs basic arithmetic operations.
 */
class Calculator
{
public:
    /**
     * @brief Adds two integers.
     * @param a First operand.
     * @param b Second operand.
     * @return Sum of both operands.
     */
    int add(int a, int b);

    /**
     * @brief Subtracts two integers.
     * @param a First operand.
     * @param b Second operand.
     * @return Difference between a and b.
     */
    int subtract(int a, int b);
};

#endif
```

| Element | Description |
|---|---|
| `/** ... */` | Doxygen documentation block |
| `@brief` | Short description |
| `@details` | Detailed description |
| `@param` | Parameter description |
| `@return` | Return value description |
| `@note` | Additional information |
| `@warning` | Important warning |
| `@see` | Reference to another element |
| `@todo` | Outstanding work |

**Discussion:** Why place documentation in the header rather than the implementation file? The header defines the public interface. Developers should understand how to use the class without inspecting its implementation. Doxygen supports documentation in both files.

## Step 4 – Generate a configuration file

From the project root:

```bash
doxygen -g
```

Expected output includes:

```text
Configuration file 'Doxyfile' created.
```

```text
doxygen-demo/
├── src/
└── Doxyfile
```

Open `Doxyfile` in the IDE. It configures documentation generation, comparable to `CMakeLists.txt` for build configuration.

## Step 5 – Configure Doxygen

Find and modify these settings in the generated file:

```ini
PROJECT_NAME           = "Calculator"
PROJECT_NUMBER         = 1.0.0
INPUT                  = src
RECURSIVE              = YES
OUTPUT_DIRECTORY       = docs
GENERATE_HTML          = YES
GENERATE_LATEX         = NO
EXTRACT_ALL            = NO
```

| Parameter | Description |
|---|---|
| `PROJECT_NAME` | Project name |
| `PROJECT_NUMBER` | Project version |
| `INPUT` | Files or directories to analyze |
| `RECURSIVE` | Includes subdirectories |
| `OUTPUT_DIRECTORY` | Documentation destination |
| `GENERATE_HTML` | Enables HTML output |
| `GENERATE_LATEX` | Enables LaTeX output |
| `EXTRACT_ALL` | Includes undocumented software entities as well |

## Step 6 – Generate documentation locally

```bash
doxygen Doxyfile
```

Inspect the terminal output. Doxygen parses source code, extracts documentation and generates output files.

```text
doxygen-demo/
├── src/
├── Doxyfile
└── docs/
    └── html/
        ├── index.html
        └── ...
```

Open the documentation in a browser.

Windows (PowerShell):

```powershell
start docs/html/index.html
```

Linux:

```bash
xdg-open docs/html/index.html
```

macOS:

```bash
open docs/html/index.html
```

Demonstrate the project overview, class list, member functions, parameter descriptions, return value descriptions and search functionality.

## Step 7 – Demonstrate incomplete documentation

Add an undocumented public method to `calculator.h`:

```cpp
int multiply(int a, int b);
```

Add its implementation to `calculator.cpp`:

```cpp
int Calculator::multiply(int a, int b)
{
    return a * b;
}
```

Configure warnings:

```ini
EXTRACT_ALL            = NO
WARNINGS               = YES
WARN_IF_UNDOCUMENTED   = YES
WARN_IF_DOC_ERROR      = YES
WARN_NO_PARAMDOC       = YES
```

Regenerate and inspect warnings:

```bash
doxygen Doxyfile
```

Add the missing documentation in the header:

```cpp
/**
 * @brief Multiplies two integers.
 * @param a First operand.
 * @param b Second operand.
 * @return Product of both operands.
 */
int multiply(int a, int b);
```

Regenerate the documentation and inspect the result again.

**Key takeaway:** Doxygen can identify certain missing documentation but cannot guarantee its correctness or quality.

## Step 8 – Generate diagrams using Graphviz (optional)

Add a second class to `calculator.h` before `#endif`:

```cpp
/**
 * @brief Extended calculator.
 */
class ScientificCalculator : public Calculator
{
public:
    /**
     * @brief Squares an integer.
     * @param a Input value.
     * @return Squared value.
     */
    int square(int a)
    {
        return a * a;
    }
};
```

Enable Graphviz:

```ini
HAVE_DOT               = YES
CLASS_GRAPH            = YES
COLLABORATION_GRAPH    = YES
CALL_GRAPH             = YES
CALLER_GRAPH           = YES
```

Regenerate:

```bash
doxygen Doxyfile
```

Inspect the inheritance diagram in the class documentation.

```mermaid
classDiagram
    Calculator <|-- ScientificCalculator
    class Calculator {
        +add()
        +subtract()
        +multiply()
    }
    class ScientificCalculator {
        +square()
    }
```

Doxygen derives these relationships from source code rather than requiring developers to maintain diagrams manually.

---

# Integration into GitLab CI/CD

## Step 9 – Prepare the Git repository

Create `.gitignore`:

```gitignore
docs/
calculator
calculator.exe
```

| File or directory | Version-controlled |
|---|---|
| `src/` | Yes |
| `Doxyfile` | Yes |
| `.gitignore` | Yes |
| `.gitlab-ci.yml` | Yes |
| `docs/` | No |
| Compiled executables | No |

Generated documentation can be reproduced from the source code and configuration file.

## Step 10 – Create a documentation job

Create `.gitlab-ci.yml` in the project root:

```yaml
stages:
  - documentation

generate-documentation:
  stage: documentation
  image: ubuntu:24.04

  before_script:
    - apt-get update
    - apt-get install --yes --no-install-recommends doxygen graphviz

  script:
    - doxygen --version
    - doxygen Doxyfile

  artifacts:
    paths:
      - docs/html/
    expire_in: 1 week
```

| Keyword | Purpose |
|---|---|
| `stage` | Assigns the job to a pipeline stage |
| `image` | Defines the container image |
| `before_script` | Installs required tools |
| `script` | Executes documentation generation |
| `artifacts` | Preserves generated documentation |
| `paths` | Specifies files to preserve |
| `expire_in` | Defines artifact retention |

This example assumes a GitLab Runner supporting container images, such as a Docker or Kubernetes executor.

## Step 11 – Trigger the CI/CD pipeline

Assuming the local project is connected to a GitLab repository:

```bash
git add .
git commit -m "Add automated Doxygen documentation"
git push
```

Navigate to **Build → Pipelines** in GitLab. Open the `generate-documentation` job and inspect its log, tool installation, documentation generation and uploaded artifacts.

Download and extract the artifacts, then open `docs/html/index.html`.

## Step 12 – Integrate documentation into an existing pipeline

```yaml
stages:
  - build
  - test
  - documentation
  - release
```

```mermaid
flowchart LR
    A[Build: CMake] --> B[Test: GoogleTest, SAST, SCA]
    B --> C[Documentation: Doxygen]
    C --> D[Release: Package and release]
```

Doxygen does not normally depend on build or test results. The job can also execute in parallel with other jobs using `needs: []` or by assigning it to an earlier stage.

## Step 13 – Enforce documentation quality in the pipeline

Modify `Doxyfile`:

```ini
WARN_AS_ERROR = FAIL_ON_WARNINGS
```

Remove the documentation of one method and push the changes:

```bash
git add .
git commit -m "Demonstrate missing documentation"
git push
```

Doxygen generates documentation but returns a non-zero exit code if warnings occur. GitLab CI marks the job as failed. In a sequential pipeline, subsequent release jobs are normally skipped.

To preserve documentation even if the job fails, extend the artifact configuration:

```yaml
artifacts:
  when: always
  paths:
    - docs/html/
  expire_in: 1 week
```

Documentation generation has now become an automated **quality gate**. It can enforce the presence of documentation and detect certain documentation errors, but cannot evaluate whether descriptions are semantically correct or meaningful.

Restore the missing comment, commit and push again to demonstrate recovery. If other warnings remain, inspect and resolve them before expecting a successful pipeline.

