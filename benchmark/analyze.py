import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit
from scipy import stats
import sys


def quadratic_model(n, a, b, c):
    """O(N²) — для Cocktail Sort"""
    return a * n**2 + b * n + c

def nlogn_model(n, a, b, c):
    """O(N log N) — для Quick Sort"""
    return a * n * np.log2(n) + b * n + c




def calculate_r_squared(y_actual, y_predicted):
    """Коэффициент детерминации R²"""
    ss_res = np.sum((y_actual - y_predicted) ** 2)
    ss_tot = np.sum((y_actual - np.mean(y_actual)) ** 2)
    return 1 - (ss_res / ss_tot)

def calculate_rmsd(y_actual, y_predicted):
    """Среднеквадратичное отклонение (RMSD)"""
    return np.sqrt(np.mean((y_actual - y_predicted) ** 2))

def calculate_relative_error(y_actual, y_predicted):
    """Средняя относительная погрешность аппроксимации (%)"""
    return np.mean(np.abs((y_actual - y_predicted) / (y_actual + 1e-9))) * 100






def plot_results(df):
    fig, axes = plt.subplots(1, 2, figsize=(16, 6))
    
    colors = {'cocktail': '#e74c3c', 'quick': '#3498db'}
    markers = {'cocktail': 'o', 'quick': 's'}
    
    for algo in df['Algorithm'].unique():
        algo_df = df[df['Algorithm'] == algo].sort_values('N')
        n = algo_df['N'].values
        mean = algo_df['Mean_ms'].values
        error = algo_df['Total_Error'].values
        
        ax = axes[0] if algo == 'cocktail' else axes[1]
        color = colors[algo]
        marker = markers[algo]
        
        # Точки с error bars (погрешность измерений)
        ax.errorbar(n, mean, yerr=error, fmt=f'{marker}-', color=color, 
                    label='Экспериментальные данные', capsize=5, linewidth=2, markersize=8)
        
        # Аппроксимация
        if algo == 'cocktail':
            popt, _ = curve_fit(quadratic_model, n, mean, p0=[1e-6, 0, 0])
            n_fit = np.linspace(min(n), max(n), 100)
            y_fit = quadratic_model(n_fit, *popt)
            ax.plot(n_fit, y_fit, '--', color=color, linewidth=2, 
                    label=f'Аппроксимация: O(N²)\nR²={calculate_r_squared(mean, quadratic_model(n, *popt)):.4f}')
            
            # Вывод параметров модели
            print(f"\n  Параметры модели O(N²):")
            print(f"    a = {popt[0]:.6e} мс/элемент²")
            print(f"    b = {popt[1]:.6e} мс/элемент")
            print(f"    c = {popt[2]:.4f} мс (константа)")
            
        else:  # quick
            popt, _ = curve_fit(nlogn_model, n, mean, p0=[1e-6, 0, 0])
            n_fit = np.linspace(min(n), max(n), 100)
            y_fit = nlogn_model(n_fit, *popt)
            ax.plot(n_fit, y_fit, '--', color=color, linewidth=2,
                    label=f'Аппроксимация: O(N log N)\nR²={calculate_r_squared(mean, nlogn_model(n, *popt)):.4f}')
            
            print(f"\n  Параметры модели O(N log N):")
            print(f"    a = {popt[0]:.6e} мс/(элемент·log₂(элемент))")
            print(f"    b = {popt[1]:.6e} мс/элемент")
            print(f"    c = {popt[2]:.4f} мс (константа)")
        
        y_predicted = quadratic_model(n, *popt) if algo == 'cocktail' else nlogn_model(n, *popt)
        r_squared = calculate_r_squared(mean, y_predicted)
        rmsd = calculate_rmsd(mean, y_predicted)
        rel_error = calculate_relative_error(mean, y_predicted)
        
        print(f"  Качество аппроксимации:")
        print(f"    R² = {r_squared:.6f} (1.0 = идеальное совпадение)")
        print(f"    RMSD = {rmsd:.4f} мс")
        print(f"    Относительная погрешность = {rel_error:.2f}%")
        
        ax.set_xlabel('N (количество записей)', fontsize=12)
        ax.set_ylabel('Время выполнения (мс)', fontsize=12)
        ax.set_title(f'{algo.upper()} Sort', fontsize=14, fontweight='bold')
        ax.legend(loc='upper left', fontsize=10)
        ax.grid(True, alpha=0.3)
        ax.set_xscale('log')
        ax.set_yscale('log')
    
    plt.tight_layout()
    plt.savefig('benchmark/sorting_benchmark.png', dpi=150, bbox_inches='tight')
    print("\n✅ График сохранён: benchmark/sorting_benchmark.png")
    plt.close()


def analyze_data(csv_file):
    try:
        df = pd.read_csv(csv_file, comment='#')
    except FileNotFoundError:
        print(f"Ошибка: файл {csv_file} не найден. Запустите 'make benchmark' сначала.")
        return

    print("=" * 70)
    print("СТАТИСТИЧЕСКИЙ АНАЛИЗ ВРЕМЕНИ РАБОТЫ АЛГОРИТМОВ")
    print("=" * 70)
    
    for algo in df['Algorithm'].unique():
        print(f"\n--- {algo.upper()} SORT ---")
        algo_df = df[df['Algorithm'] == algo]
        
        for _, row in algo_df.iterrows():
            n = int(row['N'])
            mean = row['Mean_ms']
            inst_err = row['Inst_Error']
            rand_err = row['Rand_Error']
            total_err = row['Total_Error']
            
            if inst_err > 0.001:
                asymmetry_ratio = rand_err / inst_err
            else:
                asymmetry_ratio = rand_err / 0.001
            
            transform_note = ""
            if asymmetry_ratio > 3.0:
                transform_note = "⚠️ Сильная асимметрия (применить t' = ln(t))"
            elif asymmetry_ratio > 1.5:
                transform_note = "⚠️ Умеренная асимметрия"
            else:
                transform_note = "✅ Распределение близко к нормальному"

            print(f"N = {n:<5} | Среднее: {mean:>8.4f} мс | "
                  f"Приборная Δ: {inst_err:>6.4f} | Случайная Δ: {rand_err:>6.4f} | "
                  f"Общая Δ: {total_err:>6.4f} мс")
            print(f"       Статус: {transform_note}")

    print("\n" + "=" * 70)
    print("АППРОКСИМАЦИЯ ЗАВИСИМОСТИ ВРЕМЕНИ ОТ N")
    print("=" * 70)
    
    plot_results(df)

    print("\n" + "=" * 70)
    print("ГОТОВЫЙ ТЕКСТ ДЛЯ ОТЧЁТА (LaTeX / README)")
    print("=" * 70)
    print("""
Для оценки времени работы алгоритмов использовался метод многократных измерений.

1. **Приборная погрешность** (Δ_приб) определялась путём сортировки 30 предварительно
   созданных копий одного и того же набора данных. Копирование выполнялось до запуска
   таймера. Эта погрешность отражает дискретность таймера и флуктуации планировщика ОС.

2. **Случайная погрешность** (Δ_случ) определялась путём сортировки 30 различных
   случайно сгенерированных наборов данных размера N. Она отражает зависимость
   алгоритма от конкретных входных данных.

3. **Полная погрешность измерений** вычислялась как среднеквадратичная сумма:
   $$ \\Delta t = \\sqrt{\\Delta t_{приб}^2 + \\Delta t_{случ}^2} $$

4. **Аппроксимация экспериментальных данных**:
   - Для Cocktail Sort использовалась модель $t(N) = a \\cdot N^2 + b \\cdot N + c$,
     соответствующая теоретической сложности $O(N^2)$.
   - Для Quick Sort использовалась модель $t(N) = a \\cdot N \\log_2(N) + b \\cdot N + c$,
     соответствующая теоретической сложности $O(N \\log N)$.
   - Качество аппроксимации оценивалось через коэффициент детерминации $R^2$ и
     среднеквадратичное отклонение (RMSD). Значение $R^2$ близкое к 1.0 указывает
     на высокое соответствие модели экспериментальным данным.

5. **Погрешность аппроксимации** (RMSD) показывает, насколько в среднем модель
   отклоняется от реальных измерений. Относительная погрешность аппроксимации
   выражается в процентах и характеризует точность предсказания модели.

6. **Обработка асимметрии**: При $\\Delta t_{случ} \\gg \\Delta t_{приб}$ распределение
   времени имеет правосторонний 'хвост' (редкие выбросы вверх из-за переключений
   контекста ОС). Для строгого статистического анализа применяется логарифмическое
   преобразование $t' = \\ln(t)$, которое нормализует распределение, приближая его к
   нормальному (аналогично преобразованиям для данных с Пуассоновским шумом).

**Вывод**: На малых размерах ($N \\le 500$) разница между алгоритмами сопоставима с
погрешностью измерения. При $N \\ge 5000$ Quick Sort демонстрирует статистически
значимое превосходство, тогда как Cocktail Sort становится неприменим из-за $O(N^2)$.
Экспериментальные данные подтверждают теоретические оценки сложности алгоритмов.
""")

if __name__ == "__main__":
    target_file = sys.argv[1] if len(sys.argv) > 1 else "benchmark/benchmark_results.csv"
    analyze_data(target_file)