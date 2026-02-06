#include <iostream>     // вывод сообщений в консоль
#include <filesystem>   // работа с файлами и папками
#include <vector>       // контейнер для хранения потоков
#include <thread>       // работа с потоками

#include "task_queue.h" // очередь задач
#include "worker.h"     // функция обработчика файлов


namespace fs = std::filesystem;

int main(int argc, char* argv[])
{

	// Проверяем существует ли папка и действительно ли это каталог
	fs::path rootPath = argv[1];
	if (!fs::exists(rootPath) || !fs::is_directory(rootPath)) {
		std::cerr << "Ошибка: указанный путь не является папкой\n";
		return 1;
	}

	// Создаём очередь, в которую будут складываться найденные файлы
	TaskQueue<fs::path> queue;

	// Определяем количество потоков
	unsigned int threadCount = std::thread::hardware_concurrency();
	if (threadCount == 0) {
		threadCount = 2;
	}

	// Создание потоков
	std::vector<std::thread> workers;
	for (unsigned int i = 0; i < threadCount; ++i) {
		workers.emplace_back(worker, std::ref(queue), i);
	}

	// Обход папки
	for (const auto& entry : fs::recursive_directory_iterator(rootPath)) {
		if (entry.is_regular_file()) {
			queue.push(entry.path());
		}
	}

	// Завершаем потоки
	queue.setFinished();
	for (auto& t : workers) {
		t.join();
	}

	return 0;
}
