def maximum(arr)
  return nil if arr.nil? || !arr.is_a?(Array)

  nums = arr.compact.select { |x| x.is_a?(Numeric) }
  nums.max
end