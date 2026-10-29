#include "filebrowser.h"

#include "../../os/app_registry.h"
#include "../../os/os_keyboard.h"
#include "../../os/font.h"
#include "../../os/graphics.h"
#include "../../os/ui.h"

#include "../../kernel/storage/storage.h"
#include "../../kernel/storage/vfs.h"
#include "../../kernel/core/log.h"

namespace filebrowser {
    static FilesystemEntry entries[64];
    static uint32_t entry_count = 0;
    static bool browsing = false;
    static char current_path[VFS_PATH_MAX];
    static char parent_stack[32][VFS_PATH_MAX];
    static uint32_t parent_stack_count = 0;
    static const char* new_file_name = "NEWFILE.TXT";
    static const char* new_directory_name = "NEWDIR";
    static bool renaming = false;
    static char rename_source_path[VFS_PATH_MAX];
    static char rename_name[VFS_PATH_MAX];
    static bool deleting = false;
    static bool delete_is_directory = false;
    static char delete_path[VFS_PATH_MAX];
    static char delete_name[VFS_PATH_MAX];

    static int copy_path(char* destination, const char* source) {
        if (!destination || !source) {
            return 0;
        }

        uint32_t index = 0;

        while (source[index] != '\0' && index + 1 < VFS_PATH_MAX) {
            destination[index] = source[index];
            index++;
        }

        if (source[index] != '\0') {
            return 0;
        }

        destination[index] = '\0';
        return 1;
    }

    static int make_child_path(const char* name, char* output) {
        if (!name || name[0] == '\0' || !output) {
            return 0;
        }

        uint32_t path_length = 0;
        uint32_t name_length = 0;

        while (current_path[path_length] != '\0') {
            path_length++;
        }

        while (name[name_length] != '\0') {
            if (name[name_length] == '/') {
                return 0;
            }

            name_length++;
        }

        uint32_t seperator_length = current_path[path_length - 1] == '/' ? 0 : 1;

        if (path_length + seperator_length + name_length >= VFS_PATH_MAX) {
            return 0;
        }

        for (uint32_t i = 0; i < path_length; i++) {
            output[i] = current_path[i];
        }

        uint32_t output_index = path_length;

        if (seperator_length) {
            output[output_index++] = '/';
        }

        for (uint32_t i = 0; i < name_length; i++) {
            output[output_index++] = name[i];
        }

        output[output_index] = '\0';
        return 1;
    }

    static int load_directory(const char* path) {
        char requested_path[VFS_PATH_MAX];

        if (!copy_path(requested_path, path)) {
            kernel_log("Path is too long.");
            return 0;
        }

        VfsDirectory directory;

        if (!vfs_open_directory(requested_path, &directory)) {
            kernel_log("Open directory failed.");
            return 0;
        }

        uint32_t loaded_entries = 0;

        while (loaded_entries < 64) {
            uint8_t has_entry = 0;

            if (!vfs_read_directory(&directory, &entries[loaded_entries], &has_entry)) {
                vfs_close_directory(&directory);
                kernel_log("Reading directory failed.");
                return 0;
            }

            if (!has_entry) {
                break;
            }

            loaded_entries++;
        }

        if (!vfs_close_directory(&directory)) {
            kernel_log("Closing directory failed.");
            return 0;
        }

        if (!copy_path(current_path, requested_path)) {
            kernel_log("Path is too long.");
            return 0;
        }

        entry_count = loaded_entries;
        browsing = true;
        return 1;
    }

    static void open_directory(const FilesystemEntry* entry) {
        if (!entry || parent_stack_count >= 32) {
            return;
        }

        char child_path[VFS_PATH_MAX];

        if (!make_child_path(entry->name, child_path)) {
            kernel_log("Directory path could not get constructed.");
            return;
        }

        if (!copy_path(parent_stack[parent_stack_count], current_path)) {
            kernel_log("Path is too long.");
            return;
        }

        if (!load_directory(child_path)) {
            return;
        }

        parent_stack_count++;
    }

    static void go_back() {
        if (!browsing || parent_stack_count == 0) {
            return;
        }

        uint32_t parent_index = parent_stack_count - 1;

        if (load_directory(parent_stack[parent_index])) {
            parent_stack_count = parent_index;
        }
    }

    static void create_file() {
        char file_path[VFS_PATH_MAX];

        if (!make_child_path(new_file_name, file_path)) {
            kernel_log("File path could not get constructed.");
            return;
        }

        if (!vfs_create_file_path(file_path)) {
            kernel_log("Creating file failed.");
            return;
        }

        load_directory(current_path);
    }

    static void create_directory() {
        char directory_path[VFS_PATH_MAX];

        if (!make_child_path(new_directory_name, directory_path)) {
            kernel_log("Directory path could not get constructed.");
            return;
        }

        if (!vfs_create_directory_path(directory_path)) {
            kernel_log("Creating directory failed.");
            return;
        }

        load_directory(current_path);
    }

    static void open_file(const FilesystemEntry* entry) {
        if (!entry) {
            return;
        }

        char file_path[VFS_PATH_MAX];
        FilesystemFile file;

        if (!make_child_path(entry->name, file_path) || !vfs_open_path(file_path, &file)) {
            kernel_log("Open file failed.");
            return;
        }

        kernel_log("Opened file %s", entry->name);
        vfs_close(&file);
    }

    static void finish_rename(bool commit) {
        if (!renaming && !deleting) {
            return;
        }

        renaming = false;
        keyboard_change_callback(nullptr);

        if (commit) {
            char destination_path[VFS_PATH_MAX];

            if (!make_child_path(rename_name, destination_path) || !vfs_rename_path(rename_source_path, destination_path)) {
                kernel_log("Renaiming entry failed.");
            }
        }

        load_directory(current_path);
    }

    static void rename_key_callback(uint8_t scancode) {
        if (!renaming && !deleting) {
            return;
        }

        if (scancode == 0x01) {
            finish_rename(false);
            return;
        }

        if (scancode == 0x1C) {
            finish_rename(true);
            return;
        }

        uint32_t length = 0;

        while (rename_name[length] != '\0') {
            length++;
        }

        if (scancode == 0x0E) {
            if (length > 0) {
                rename_name[length - 1] = '\0';
            }

            return;
        }

        char character = keyboard_get_character(scancode);

        if (character != '\0' && length + 1 < sizeof(rename_name)) {
            rename_name[length] = character;
            rename_name[length + 1] = '\0';
        }
    }

    static void begin_rename(const FilesystemEntry* entry) {
        if (!entry || !make_child_path(entry->name, rename_source_path) || !copy_path(rename_name, entry->name)) {
            kernel_log("Renaming could not be started.");
            return;
        }

        renaming = true;
        keyboard_change_callback(rename_key_callback);
    }

    static void finish_delete(bool confirm) {
        if (!deleting) {
            return;
        }

        deleting = false;

        if (confirm) {
            int deleted = delete_is_directory ? vfs_delete_directory(delete_path) : vfs_delete_file(delete_path);

            if (!deleted) {
                kernel_log("Deleting entry failed.");
            }
        }

        load_directory(current_path);
    }

    static void begin_delete(const FilesystemEntry* entry) {
        if (!entry || !make_child_path(entry->name, delete_path) || !copy_path(delete_name, entry->name)) {
            kernel_log("Deleting could not be started.");
            return;
        }

        delete_is_directory = entry->is_directory != 0;
        deleting = true;
    }

    static void draw_directory(Window* window) {
        int content_x = ui_window_content_x(window);
        int content_y = ui_window_content_y(window);
        int content_width = ui_window_content_width(window);
        font_draw_text(content_x + 20, content_y + 20, current_path, 0xFFFFFFFF);

        if (graphics_button(content_x + 20, content_y + 50, 80, 30, 0xFF606060, "Back", 0xFFFFFFFF)) {
            if (!renaming && !deleting) {
                go_back();
                return;
            }
        }

        if (graphics_button(content_x + 110, content_y + 50, 135, 30, 0xFF606060, "New File", 0xFFFFFFFF)) {
            if (!renaming && !deleting) {
                create_file();
                return;
            }
        }

        if (graphics_button(content_x + 255, content_y + 50, 160, 30, 0xFF606060, "New Folder", 0xFFFFFFFF)) {
            if (!renaming && !deleting) {
                create_directory();
                return;
            }
        }

        for (uint32_t i = 0; i < entry_count; i++) {
            FilesystemEntry* entry = &entries[i];
            int y = content_y + 105 + (int)i * 35;

            if (entry->is_directory) {
                font_draw_text(content_x + 25, y, "[DIR]", 0xFFFFFFFF);
            }
            else {
                font_draw_text(content_x + 25, y, "[FILE]", 0xFFFFFFFF);
            }

            font_draw_text(content_x + 120, y, entry->name, 0xFFFFFFFF);

            if (!entry->is_directory) {
                font_draw_number(content_x + 500, y, entry->size, 0xFFFFFFFF);
                font_draw_text(content_x + 590, y, "bytes", 0xFFFFFFFF);
            }

            if (entry->is_directory) {
                if (graphics_button(content_x + (content_width - 20 - 80), y - 10, 80, 30, 0xFF606060, "Open", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        open_directory(entry);
                        return;
                    }
                }

                if (graphics_button(content_x + (content_width - 20 - 80 - 10 -120), y - 10, 120, 30, 0xFF606060, "Rename", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        begin_rename(entry);
                        return;
                    }
                }

                if (graphics_button(content_x + (content_width - 20 - 80 - 10 - 120 - 10 - 120), y - 10, 120, 30, 0xFF606060, "Delete", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        begin_delete(entry);
                        return;
                    }
                }
            }
            else {
                if (graphics_button(content_x + (content_width - 20 - 80), y - 10, 80, 30, 0xFF606060, "Open", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        open_file(entry);
                        return;
                    }
                }

                if (graphics_button(content_x + (content_width - 20 - 80 - 10 - 120), y - 10, 120, 30, 0xFF606060, "Rename", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        begin_rename(entry);
                        return;
                    }
                }

                if (graphics_button(content_x + (content_width - 20 - 80 - 10 - 120 - 10 - 120), y - 10, 120, 30, 0xFF606060, "Delete", 0xFFFFFFFF)) {
                    if (!renaming && !deleting) {
                        begin_delete(entry);
                        return;
                    }
                }
            }
        }

        if (renaming || deleting) {
            int content_height = ui_window_content_height(window);
            graphics_rectangle(content_x, content_y, content_width, content_height, 0xA0000000);
            int dialog_width = 500;
            int dialog_height = 190;
            int dialog_x = content_x + (content_width - dialog_width) / 2;
            int dialog_y = content_y + (content_height - dialog_height) / 2;
            graphics_rectangle(dialog_x, dialog_y, dialog_width, dialog_height, 0xFF25282E);

            if (renaming) {
                font_draw_text(dialog_x + 20, dialog_y + 20, "New name:", 0xFFFFFFFF);
                graphics_rectangle(dialog_x + 20, dialog_y + 45, 400, 30, 0xFF303030);
                font_draw_text(dialog_x + 25, dialog_y + 55, rename_name, 0xFFFFFFFF);

                if (graphics_button(dialog_x + 20, dialog_y + 90, 110, 30, 0xFF606060, "Rename", 0xFFFFFFFF)) {
                    finish_rename(true);
                }

                if (graphics_button(dialog_x + 145, dialog_y + 90, 110, 30 , 0xFF606060, "Cancle", 0xFFFFFFFF)) {
                    finish_rename(false);
                }

                font_draw_text(dialog_x + 20, dialog_y + 140, "Enter confirms, Esc cancels", 0xFFAAAAAA);
            }
            else if (deleting) {
                font_draw_text(dialog_x + 20, dialog_y + 20, "Delete entry?", 0xFFFFFFFF);
                graphics_rectangle(dialog_x + 20, dialog_y + 45, 400, 30, 0xFF303030);
                font_draw_text(dialog_x + 25, dialog_y + 55, delete_name, 0xFFFFFFFF);
                font_draw_text(dialog_x + 20, dialog_y + 90, delete_is_directory ? "This deletes the folder and its contents." : "This deletes the file.", 0xFFCCCCCC);

                if (graphics_button(dialog_x + 20, dialog_y + 120, 110, 30, 0xFF606060, "Delete", 0xFFFFFFFF)) {
                    finish_delete(true);
                }

                if (graphics_button(dialog_x + 145, dialog_y + 120, 110, 30 , 0xFF606060, "Cancle", 0xFFFFFFFF)) {
                    finish_delete(false);
                }
            }

            return;
        }
    }

    static void draw_content(Window* window) {
        if (!browsing) {
            font_draw_text(ui_window_content_x(window) + 20, ui_window_content_y(window) + 20, "filesystem root could not be opened.", 0xFFFFFFFF);
            return;
        }

        draw_directory(window);
    }

    Window* init() {
        parent_stack_count = 0;
        renaming = false;

        if (!load_directory("/")) {
            browsing = false;
        }

        Window* window = ui_create_window(60, 60, 800, 450, "Filebrowser", 0xFF000000, 0xFF808080, 0xFFFFFFFF, nullptr, draw_content);
        return window;
    }
}

REGISTER_APP(filebrowser);