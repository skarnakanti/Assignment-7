# stats.py

class StatisticsCalculator:
    def __init__(self, data_list):
        self.data = data_list

    def calculate_mean(self):
        if not self.data:
            return 0
        return sum(self.data) / len(self.data)

    def calculate_median(self):
        if not self.data:
            return 0
        sorted_data = sorted(self.data)
        n = len(sorted_data)
        mid = n // 2
        
        if n % 2 == 0:
            return (sorted_data[mid - 1] + sorted_data[mid]) / 2.0
        return sorted_data[mid]

    def calculate_mode(self):
        if not self.data:
            return []
            
        freq = {}
        # Utilizing Python dictionaries to count occurrences
        for num in self.data:
            freq[num] = freq.get(num, 0) + 1
            
        max_count = max(freq.values())
        return [k for k, v in freq.items() if v == max_count]

if __name__ == "__main__":
    data = [4, 1, 2, 2, 3, 4, 4, 5]
    calc = StatisticsCalculator(data)
    
    print(f"Data: {data}")
    print(f"Mean: {calc.calculate_mean():.2f}")
    print(f"Median: {calc.calculate_median():.2f}")
    print(f"Mode: {calc.calculate_mode()}")