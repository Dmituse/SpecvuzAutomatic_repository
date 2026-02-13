#pragma once

#include <queue>               // контейнер для хранения задач
#include <mutex>               // защита общего доступа
#include <condition_variable>  // ожидание появления задач

// Создаем очередь для потоков
template<typename T>
class TaskQueue {
public:
	void push(T value) {
		{
			// Защита очереди
			std::lock_guard<std::mutex> lock(mutex_);
			queue_.push(std::move(value));

		}
		// Сообщаем потоку о новой задаче
		cv_.notify_one();
	}

	bool pop(T& value) {
		std::unique_lock<std::mutex> lock(mutex_);

		// Ждём появления задач или завершения работы
		cv_.wait(lock, [&]() {
			return !queue_.empty() || finished_;
			});

		if (queue_.empty()) {
			return false;
		}

		value = std::move(queue_.front());
		queue_.pop();
		return true;
	}

	// Сообщаем, что новые задачи добавляться не будут
	void setFinished() {
		{
			std::lock_guard<std::mutex> lock(mutex_);
			finished_ = true;
		}

		cv_.notify_all();
	}
private:
	// Очередь задач
	std::queue<T> queue_;
	// Защтьа доступа к очереди
	std::mutex mutex_;
	//Ожидание задач
	std::condition_variable cv_;
	// Флажок новых задач
	bool finished_ = false;
};
