#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "radar.h"

#define TX_PIN GPIO_NUM_5
#define RX_PIN GPIO_NUM_4

#define MAX_OBJECTS 20   // adjust based on radar

void app_main(void)
{
    printf("Radar Init...\n");

    if (radar_init(TX_PIN, RX_PIN) != ESP_OK)
    {
        printf("Radar Init Failed\n");
        return;
    }

    radar_frame_t objects[MAX_OBJECTS];
    int obj_count = 0;

    int cmd = 0;

    printf("\nCommands:\n");
    printf("1 -> Distance (all objects)\n");
    printf("2 -> Angle (all objects)\n");
    printf("3 -> Speed (all objects)\n");
    printf("4 -> X (all objects)\n");
    printf("5 -> Y (all objects)\n\n");

    while (1)
    {
        radar_frame_t frame;

        // 🔁 Collect incoming frames (UPDATED LOGIC)
        if (radar_receive(&frame))
        {
            int id = radar_object_id(&frame);
            int found = 0;

            // Check if object already exists
            for (int i = 0; i < obj_count; i++)
            {
                if (radar_object_id(&objects[i]) == id)
                {
                    objects[i] = frame;  // ✅ Update existing object
                    found = 1;
                    break;
                }
            }

            // If new object, add it
            if (!found && obj_count < MAX_OBJECTS)
            {
                objects[obj_count++] = frame;
            }
        }

        // ⌨️ Read command
        if (scanf("%d", &cmd) > 0)
        {
            printf("\n------ OBJECT LIST ------\n");

            if (obj_count == 0)
            {
                printf("No objects detected\n");
            }

            for (int i = 0; i < obj_count; i++)
            {
                printf("ID: %d | ", radar_object_id(&objects[i]));

                switch (cmd)
                {
                    case 1:
                        printf("Dist: %.2f m\n", radar_distance(&objects[i]));
                        break;

                    case 2:
                        printf("Angle: %.2f deg\n", radar_angle(&objects[i]));
                        break;

                    case 3:
                        printf("Speed: %.2f km/h\n", radar_speed(&objects[i]));
                        break;

                    case 4:
                        printf("X: %.2f m\n", radar_x(&objects[i]));
                        break;

                    case 5:
                        printf("Y: %.2f m\n", radar_y(&objects[i]));
                        break;

                    default:
                        printf("Invalid command\n");
                        break;
                }
            }

            printf("--------------------------\n");

            // ❗ OPTIONAL: comment this if you want continuous tracking
            obj_count = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}