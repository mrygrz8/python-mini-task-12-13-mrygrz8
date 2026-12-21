import threading
import time
from queue import Queue


def producer(queue, tasks, n):
    for task in tasks:
        queue.put(task)

    for i in range(n):
        queue.put(None)


def consumer(queue, answers, lock):
    while True:
        task = queue.get()
        if task is None:
            return

        size, value, times = task
        a = [[value ** (i + j) for j in range(size)] for i in range(size)]
        result = a

        for step in range(1, times):
            b = [[0.0] * size for i in range(size)]
            for i in range(size):
                for j in range(size):
                    for k in range(size):
                        b[i][j] += result[i][k] * a[k][j]
            result = b

        total = sum(sum(row) for row in result)

        with lock:
            answers.append((task, total))


def example(n):
    tasks = [
        (90, 0.99, 3),
        (91, 0.98, 3),
        (92, 0.97, 3),
        (93, 0.96, 3),
        (94, 0.99, 3),
        (95, 0.98, 3),
        (96, 0.97, 3),
        (97, 0.96, 3),
    ]

    queue = Queue()
    answers = []
    lock = threading.Lock()

    p = threading.Thread(target=producer, args=(queue, tasks, n))
    consumers = []
    for i in range(n):
        t = threading.Thread(target=consumer, args=(queue, answers, lock))
        consumers.append(t)

    start = time.perf_counter()
    p.start()
    for t in consumers:
        t.start()

    p.join()
    for t in consumers:
        t.join()
    elapsed = time.perf_counter() - start

    print(f"\n1 producer, {n} consumer(s) | Time: {elapsed:.3f} s")
    for task, total in sorted(answers):
        print(f"{task} -> {total}")


for n in (1, 2, 4):
    example(n)
