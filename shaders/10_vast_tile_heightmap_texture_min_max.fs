/* Reduction pass for the heightmap texture to find the min and max height */
#version 330 core

layout(location = 0) out vec2 outMinMax; /* r = min height, g = max height */

uniform sampler2DArray u_heightmap;
uniform int            u_layer;
uniform ivec2          u_tex_size;

void main()
{
    float min_h =  1e30;
    float max_h = -1e30;

    int y, x;

    for (y = 0; y < u_tex_size.y; ++y)
    {
        for (x = 0; x < u_tex_size.x; ++x)
        {
            float h = texelFetch(u_heightmap, ivec3(x, y, u_layer), 0).r;
            min_h = min(min_h, h);
            max_h = max(max_h, h);
        }
    }

    outMinMax = vec2(min_h, max_h);
}
