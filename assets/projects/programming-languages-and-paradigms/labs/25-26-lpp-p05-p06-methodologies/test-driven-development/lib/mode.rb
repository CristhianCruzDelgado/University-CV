def mode(arr)
  return nil if arr.nil? || !arr.is_a?(Array)

  nums = arr.compact.select { |x| x.is_a?(Numeric) }
  return nil if nums.empty?

  counts = Hash.new(0)
  nums.each { |x| counts[x] += 1 }
  max_count = counts.values.max
  modes = counts.select { |_, v| v == max_count }.keys
  modes.length == 1 ? modes.first : modes
end