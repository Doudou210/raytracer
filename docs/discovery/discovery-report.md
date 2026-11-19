# Discovery report

## Problem statement

The film studio needs reliable rendering software that developers can easily understand, maintain and extend, as AI-generated code can work correctly while remaining difficult to debug and modify.

## Client interview summary

### Rendering time and bottlenecks

**Need:** A renderer that makes efficient use of the studio’s existing CPU render farm to reduce rendering time, especially for complex scenes.

> **Q (Yaya SOW):** "What takes the most time in your rendering process?"
>
> **A:** "Rendering the final images takes the most time, especially for scenes with complex lighting and reflections. When we make changes to a scene, we have to render it again, which can delay the whole production."

**My conclusion:** Rendering complex scenes and repeating renders after changes could be major sources of delay. We need to confirm these bottlenecks with the client and measure performance on representative scenes to identify where improvements are needed.

### Open questions

- What types of scenes should the renderer support, and how realistic should the results be?
- What file format will describe the objects, materials, lights and camera?
- What rendering time would be acceptable for a single image, and on what hardware?
- How should the software report errors and handle interrupted renders?
- Which features are priorities for the first version?
- How will partner studios contribute to the code and validate their changes?



## State of the art


| Solution                          | Maker              | Licence | Pricing (date checked)               | Capabilities                                   | Sources                             |
| --------------------------------- | ------------------ | ------- | ------------------------------------ | ---------------------------------------------- | ----------------------------------- |
| Blender, with its Cycles renderer | Blender Foundation | GPL     | Free — verification date to be added | Path-traced image rendering using a CPU or GPU | [Blender](https://www.blender.org/) |


Blender provides a useful starting point for studying the capabilities of an existing renderer. This comparison should be expanded to other solutions to better understand their strengths and limitations. Our project aims to build a renderer suited to the studio’s needs, with readable, tested and documented code that several teams can maintain and extend over time.

## What is ray tracing?

Ray tracing is a rendering technique that simulates how light interacts with objects in a 3D scene. For each pixel, the renderer sends one or more rays from a virtual camera and finds the surfaces they intersect. It then calculates the pixel’s colour based on materials, lighting and, depending on the renderer’s features, shadows, reflections and transparency.

**Sources:**

- [Ray Tracing in One Weekend — Peter Shirley, Trevor David Black and Steve Hollasch](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
- [Wikipedia — Ray tracing](https://fr.wikipedia.org/wiki/Ray_tracing)
- [Physically Based Rendering — Introduction](https://pbr-book.org/4ed/Introduction)

## What is C++?

C++ is a compiled programming language used to build fast software. It is suitable for a ray tracer because rendering requires many calculations. Unlike Java, C++ requires developers to pay more attention to how memory is used and released.

### Programming paradigms

C++ supports several programming approaches. Procedural programming organises operations into functions. Object-oriented programming groups data and behaviour into classes, for example to represent a camera, a scene or a material. Generic programming uses templates to create algorithms and data structures that work with different types. In our project, these approaches can be combined to keep the code clear and easy to extend.

### What to watch out for

Resource management requires particular care: using an object after its destruction, accessing an invalid pointer or reading outside an array’s bounds can cause errors that are difficult to understand. Standard containers and smart pointers help reduce these risks. For the ray tracer, we must also consider numerical precision and data sharing between parallel tasks. Tests, analysis tools and performance measurements will help us check the software’s reliability and guide optimisation.

**C++ sources:**

- [Microsoft Learn — C++ documentation](https://learn.microsoft.com/fr-fr/cpp/cpp/?view=msvc-170)
- [cppreference — C++ language reference](https://fr.cppreference.com/cpp)

