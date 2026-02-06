#pragma once

#include "task_queue.h"   // очередь с файлами для обработки
#include <filesystem>     // работа с путями к файлам

// Функция обработки файлов
void worker(TaskQueue<std::filesystem::path>& queue, int id);

