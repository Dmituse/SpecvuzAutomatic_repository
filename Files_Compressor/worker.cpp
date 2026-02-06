#include "worker.h"
#include <iostream>      // вывод сообщений в консоль
#include <thread>        // работа с потоками
#include <cstdlib>
#include <filesystem>    

namespace fs = std::filesystem;

void worker(TaskQueue<fs::path>& queue, int id) {

	fs::path file;

	// Определяем путь к 7-Zip в зависимости от ОС
#ifdef _WIN32
	std::string sevenZipPath = "C:\\Program Files\\7-Zip\\7z.exe";
#else
	std::string sevenZipPath = "/usr/bin/7z"; // Linux/macOS
#endif

	while (queue.pop(file)) {
		{
			fs::path archivePath = file;
			archivePath += ".7z";

			std::string command = "7z a \"" + archivePath.string() + "\" \"" + file.string() + "\" -y";

			std::cout << "Поток " << id << "Сжимаю файл: "
				<< file << std::endl;

			int result = system(command.c_str());
		}

	}
	std::cout << "Поток " << id << std::endl << "Работа завершена\n";
}
