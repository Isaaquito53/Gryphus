<img width="915" height="211" alt="image" src="https://github.com/user-attachments/assets/a8748cc4-3a27-4512-8f83-f679d09822ea" />

---

**Gryphus** is a 3D graph editor made in C++ using the Vulkan API.

# Content:

You can find the same directories as in my repo [Another-Vulkan-Base](https://github.com/Isaaquito53/Another-Vulkan-Base). Additionaly, this project has a more specific architecture:

<img width="1223" height="607" alt="image" src="https://github.com/user-attachments/assets/d1b61852-2072-4f35-8d2e-0e1f3bb338ac" />

- **VulkanCore:**
  - App: this class stores everything about this project, both "Vulkan and CPU classes". Although, app has three members, the window where everything is viewed, the instance of Vulkan and the pipeline where *all the magic happens*. This pipeline has a SceneTranslator member, who is in charge of interpret CPU data and translate it into Vulkan or GPU buffers data.
  - SceneTranslator: to translate this CPU data to GPU buffers data it has to have two members. The first one and the most important for a user of this project is the Scene. The second class is a bunch of GeometryBuffers.
  - GeomtryBuffers: think, if we want to represent different things in a window we need different geometries and, in any GPU graphics API we need vertexs and indices to represent a geometry. Moreover, we can add instances to use Instanced Rendering, that has a better performance than doing a drawcall everytime that we want to draw the same geometry, that is why inside the GeometryBuffers class we manage a vertex, an index and an instance VkBuffer. Apart from that, it also has a pointer to a Geometry.
  - Vertex: this, in fact is both a VulkanCore and NoVulkan file, because it contains some structures needed to describe a geometry in CPU, but also functions used in the pipeline to tell Vulkan how to interpret this data when found inside a VkBuffer (which corresponds to the definition of binding and attribute descriptors for vertexs, indices and instances).
- **NoVulkan:**
  - Scene: it is the main class of the CPU side. It has two type of members: the Camera and the needed Geometries.
  - Geometry: a CPU base class for the CPU representation of a geometry. This class has a vector of vertex and indices to define a geometry and a vector of the instances that we want to draw.
  - Camera: in charge of managing everything about the point of view.

In this diagram you can see that SceneTranslator, Scene and Camera are inside a sub-box named "C++ & ImGui". SceneTranslator has a bunch of functions dedicated to manage and show ImGui menus which the user can use to edit the scene, but Scene and Camera are inside this sub-box because of they ocassionaly use ImGui to get user keyboard or mouse inputs.

# Features:

This project does not has a clear objective or a defined problem to solve. I made this purely for the learning experience (how to *connect, move, add and delete nodes in a* **3D environment**, and how to *represent this connections using* **bezier curves**).

- Add, delete and select cubes.
- Connect cubes using a new bezier curve (C + right click)
- Move cubes or bezier curve's second point (T + right click)
- Change point of view (spherical view: left click + moving mouse + W + S, free view: left click + moving mouse + W + S + A + D + Shift + SpaceBar)
- Create a new cube and bezier curve connection from an existing cube.
- Enable a 2D editor mode (because creating and editing graphs in 3D can be very tricky).

# How to use Gryphus:
Check out this video about how I made the banner of this repo: https://bsky.app/profile/izzqy.bsky.social/post/3n3cjzo25js2o

---

Made by Isaaquito53 aka izzqy

