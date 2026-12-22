import os
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from sklearn.linear_model import LinearRegression

os.makedirs('results', exist_ok=True)

CSV = 'results/benchmark_results.csv'
df = pd.read_csv(CSV)
print(f"Загружено {len(df)} строк")

def plot_data(data, title, fname):
    data = data.sort_values('Size')
    x = data['Size'].values.astype(float)
    y_ins = data['InsMean'].values.astype(float)
    y_merge = data['MergeMean'].values.astype(float)

    if len(x) < 2:
        return

    plt.figure(figsize=(10, 6))
    plt.plot(x, y_ins, 'o-', label='Прямое включение', color='red')
    plt.plot(x, y_merge, 's-', label='Слияние', color='blue')
    plt.xlabel('Размер (n)')
    plt.ylabel('Время (сек)')
    plt.title(f'Обычный: {title}')
    plt.legend()
    plt.grid(True)
    plt.savefig(f'results/{fname.replace(".png", "")}_normal.png')
    plt.close()

    mask = (x > 0) & (y_ins > 0) & (y_merge > 0)
    log_x = np.log(x[mask]).reshape(-1, 1)
    log_y_ins = np.log(y_ins[mask])
    log_y_merge = np.log(y_merge[mask])

    model_ins = LinearRegression().fit(log_x, log_y_ins)
    a_ins = model_ins.coef_[0]
    b_ins = model_ins.intercept_

    model_merge = LinearRegression().fit(log_x, log_y_merge)
    a_merge = model_merge.coef_[0]
    b_merge = model_merge.intercept_

    plt.figure(figsize=(10, 6))

    plt.plot(log_x, log_y_ins, 'o', color='red', label='Прямое включение (log)')
    plt.plot(log_x, log_y_merge, 's', color='blue', label='Слияние (log)')

    x_line = np.linspace(log_x.min(), log_x.max(), 100).reshape(-1, 1)
    plt.plot(x_line, model_ins.predict(x_line), '--', color='red', lw=2,
             label=f'Тренд: наклон = {a_ins:.2f}, сдвиг = {b_ins:.2f}')
    plt.plot(x_line, model_merge.predict(x_line), '--', color='blue', lw=2,
             label=f'Тренд: наклон = {a_merge:.2f}, сдвиг = {b_merge:.2f}')

    plt.xlabel('log(n)')
    plt.ylabel('log(Время)')
    plt.title(f'Логарифмический: {title}')
    plt.legend()
    plt.grid(True)
    plt.savefig(f'results/{fname}')
    plt.close()

    print(f"{title}: Прямое включение наклон={a_ins:.2f}, Слияние наклон={a_merge:.2f}")

plot_data(df, 'Все данные', 'plot_all.png')

if 'Range' in df.columns:
    for name, group in df.groupby('Range'):
        print(f"\n=== {name} ===")
        plot_data(group, name, f'plot_{name}.png')

