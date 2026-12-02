# ...existing code...
def mean(arr)
  return nil if arr.nil? || !arr.is_a?(Array)

  # remove nil and non-numeric values
  filtered = arr.compact.select { |x| x.is_a?(Numeric) }
  return nil if filtered.empty?

  filtered.sum.to_f / filtered.length
end
# ...existing code...