void kernel_main() {

    // VGA text-mode video memory
    volatile char* video_memory = (volatile char*)0xB8000;

    // Welcome message
    const char* message =
        "Welcome to nandOS! Successfully booted into 32-bit Protected Mode.";

    // White text on black background
    char color_attribute = 0x0F;

    // Clear the screen
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = color_attribute;
    }

    // Display welcome message
    int index = 0;
    int video_offset = 0;

    while (message[index] != '\0') {

        video_memory[video_offset] = message[index];
        video_memory[video_offset + 1] = color_attribute;

        index++;
        video_offset += 2;
    }
}
