import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('benchmark_results.csv')

plt.figure(figsize=(10, 6))
plt.plot(df['Size'], df['InsertionSort'], marker='o', label='Прямое включение (O(n^2))')
plt.plot(df['Size'], df['MergeSort'], marker='s', label='Слияние (O(n log n))')
plt.xlabel('Размер массива (количество элементов)')
plt.ylabel('Время выполнения (секунды)')
plt.title('Сравнение времени сортировки')
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig('benchmark_plot.png')
print("График сохранен в benchmark_plot.png")