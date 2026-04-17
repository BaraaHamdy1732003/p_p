#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#include "jpeg.h"
#include "vec.h"
#include "renderer.h"
#include "sphere.h"
#include "util.h"
#include "vec.h"

int main(int argc, char **argv)
{
    // ****************************************************

    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // ****************************************************

    srand(time(nullptr));

    struct renderer renderer;

    // max ray intersections
    renderer.max_depth = 100;

    // image size
    renderer.image_width = 1000;
    renderer.image_height = 1000;

    // background color
    renderer.bg_color = vec_set_all(0.0025f);

    // camera settings
    renderer.camera_pos = (struct vec) { .x = 0.0f, .y = 0.0f, .z = -5.0 };
    renderer.sensor_pos = (struct vec) { .x = 0.0f, .y = 0.0f, .z = -4.76 };
    renderer.sensor_width = 0.2f;
    renderer.sensor_height = 0.2f;

    renderer_init(&renderer);

    if (rank == 0)
        printf("renderer_init: done\n");

    struct sphere *sph1 = new(struct sphere);
    sph1->center = VEC_ZERO;
    sph1->radius = 1.0f;
    sph1->color = (struct vec) { .x = 0.8f, .y = 0.8f, .z = 0.8f };
    sph1->roughness = 1.0f;
    sph1->is_light_source = false;

    struct sphere *sph2 = new(struct sphere);
    sph2->center = (struct vec) { .x = 0.0f, .y = -6.0f, .z = 0.0f };
    sph2->radius = 5.0f;
    sph2->color = (struct vec) { .x = 0.7f, .y = 0.7f, .z = 0.9f };
    sph2->roughness = 1.0f;
    sph2->is_light_source = false;

    struct sphere *sph3 = new(struct sphere);
    sph3->center = (struct vec) { .x = 1.5f, .y = 0.0f, .z = 0.0f };
    sph3->radius = 0.5f;
    sph3->color = (struct vec) { .x = 0.9f, .y = 0.9f, .z = 0.0f };
    sph3->roughness = 0.0f;
    sph3->is_light_source = false;

    struct sphere *sph4 = new(struct sphere);
    sph4->center = (struct vec) { .x = 1.3f, .y = -0.8f, .z = -0.5f };
    sph4->radius = 0.1f;
    sph4->color = (struct vec) { .x = 1.0f, .y = 1.0f, .z = 1.0f };
    sph4->roughness = 0.0f;
    sph4->is_light_source = true;

    struct sphere *sph5 = new(struct sphere);
    sph5->center = (struct vec) { .x = 0.0f, .y = 10.0f, .z = 0.0f };
    sph5->radius = 2.0f;
    sph5->color = vec_set_all(0.5);
    sph5->roughness = 0.0f;
    sph5->is_light_source = true;

    renderer.sphere_count = 5;
    renderer.spheres = newarr(struct sphere *, renderer.sphere_count);
    renderer.spheres[0] = sph1;
    renderer.spheres[1] = sph2;
    renderer.spheres[2] = sph3;
    renderer.spheres[3] = sph4;
    renderer.spheres[4] = sph5;

    if (rank == 0)
        printf("setup_scene: done\n");

    // ***************************************************

    if (rank > 0)
    {
        size_t stripe_size = renderer.image_height / (size - 1);
        size_t row_start = (rank - 1) * stripe_size;
        size_t row_end = rank == size - 1
            ? renderer.image_height
            : row_start + stripe_size;

        renderer_render_mpi(&renderer, 1'000, row_start, row_end);
    }
    else
    {
        for (size_t i = 1; i < size; i++)
        {
            size_t stripe_size = renderer.image_height / (size - 1);
            size_t row_start = (i - 1) * stripe_size;
            size_t row_end = i == size - 1
                ? renderer.image_height
                : row_start + stripe_size;

            size_t idx = row_start * renderer.image_width;
            size_t pix_count = (row_end - row_start) * renderer.image_width;

            MPI_Recv(&renderer.r[idx],
                     pix_count,
                     MPI_FLOAT,
                     i,
                     101,
                     MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);

            MPI_Recv(&renderer.g[idx],
                     pix_count,
                     MPI_FLOAT,
                     i,
                     102,
                     MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);

            MPI_Recv(&renderer.b[idx],
                     pix_count,
                     MPI_FLOAT,
                     i,
                     103,
                     MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
        }
    }

    if (rank == 0)
        printf("renderer_render_mpi: done\n");

    // ***************************************************

    if (rank == 0)
    {
        renderer_adjust_colors(&renderer, 0.06f);
        printf("renderer_adjust_colors: done\n");
        save_jpeg("render_mpi.jpg", &renderer);
        printf("save_jpeg: done\n");
        renderer_free(&renderer);
        printf("renderer_free: done\n");
    }

    // ****************************************************

    MPI_Finalize();

    // ****************************************************

    return EXIT_SUCCESS;
}
