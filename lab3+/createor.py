import random

def create_sorted_numbers_file():
    """
    Создает файл с заданным количеством чисел по возрастанию в указанном промежутке
    Все параметры вводятся с клавиатуры
    """
    # Ввод параметров с клавиатуры
    filename = input("Введите название файла: ")
    count = int(input("Введите количество чисел: "))
    min_val = int(input("Введите минимальное значение: "))
    max_val = int(input("Введите максимальное значение: "))
    
    # Генерируем случайные числа в указанном диапазоне
    numbers = []
    available_numbers = list(range(min_val, max_val + 1))
    
    # Если нужно меньше чисел, чем доступно в диапазоне - выбираем случайные
    if count < len(available_numbers):
        numbers = random.sample(available_numbers, count)
    else:
        numbers = available_numbers[:count]
    
    # Сортируем по возрастанию
    numbers.sort()
    
    # Записываем в файл
    with open(filename, 'w', encoding='utf-8') as file:
        file.write(f"{count}\n")
        for number in numbers:
            file.write(f"{number}\n")
    
    print(f"Файл '{filename}' успешно создан!")
    print(f"Количество чисел: {count}")
    print(f"Диапазон: от {min(numbers)} до {max(numbers)}")

    file.close()

# Запуск программы
if __name__ == "__main__":
    create_sorted_numbers_file()