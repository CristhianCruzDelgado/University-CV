def mean_and_mode(array)
  mean = nil
  mode = nil

  # Create the threads
  mean_thread = Thread.new do
    mean = array.sum.to_f / array.size
  end

  mode_thread = Thread.new do
    counts = array.tally
    mode = counts.max_by { |_, v| v }[0]
  end

  # Wait for both threads to finish
  mean_thread.join
  mode_thread.join

  [mean, mode]
end
