def calculate_mean(numbers)
  return 0 if numbers.empty?
  sum = 0
  numbers.each do |num|
    sum += num
  end
  mean = sum.to_f / numbers.size
  mean
end

def calculate_median(numbers)
  return 0 if numbers.empty?
  sorted = numbers.sort
  n = sorted.size
  half = n / 2
  if n.odd?
    sorted[half]
  else
    (sorted[half - 1] + sorted[half]).to_f / 2
  end
end

def calculate_mode(numbers)
  return 0 if numbers.empty?
  frequencies = Hash.new(0)
  numbers.each { |num| frequencies[num] += 1 }
  max_frequency = frequencies.values.max
  modes = frequencies.select { |k, v| v == max_frequency }.keys
  if modes.size == 1
    modes.first
  else
    modes
  end
end

def calculate_maximum(numbers)
  return 0 if numbers.empty?
  max = numbers.first
  numbers.each do |num|
    max = num if num > max
  end
  max
end

def calculate_minimum(numbers)
  return 0 if numbers.empty?
  min = numbers.first
  numbers.each do |num|
    min = num if num < min
  end
  min
end

def calculate_standard_deviation(numbers)
  return 0 if numbers.empty?
  mean = calculate_mean(numbers)
  sum_of_squares = 0.0
  numbers.each do |num|
    sum_of_squares += (num - mean) ** 2
  end
  variance = sum_of_squares / numbers.size
  Math.sqrt(variance)
end