def median(arr)
  return nil if arr.nil? || !arr.is_a?(Array)

  nums = arr.compact.select { |x| x.is_a?(Numeric) }.sort
  return nil if nums.empty?

  mid = nums.length / 2
  if nums.length.odd?
    nums[mid]
  else
    (nums[mid - 1] + nums[mid]) / 2.0
  end
end