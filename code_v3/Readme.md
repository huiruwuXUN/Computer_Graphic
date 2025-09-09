# Readme.md

## Project Overview

This project is based on the framework provided in hw4. The primary modifications were made in the `Scene.cpp` file to enhance the functionality.

## Background

Our research focuses on simulating the lighting effects on objects within complex media, based on "Monte Carlo Methods for Improved Rendering." We combined the Monte Carlo method with path sampling, direction sampling, and phase function sampling to simulate complex lighting scenarios. This allows us to better predict the propagation, reflection, and scattering of light in different media.


## Basic Usage

### Build the Project

Follow these steps to build and run the project:

1. **Navigate to the project directory**:
    ```bash
    cd your_project_directory
    ```

2. **Build the project**:
    ```bash
    mkdir build
    cd build
    cmake ..
    make
    ```

3. **Run the application**:
    ```bash
    ./RayTracing 5
    ```

This command will execute the ray tracing program with the provided arguments.

