defmodule Sol do
  def solve(filename) do
    contents = File.read!(filename)
    lines = String.split(contents, "\n", [{:trim, true}])
    parsed = Enum.map(lines, &Sol.parse_line/1)
    map = Map.new(parsed)
    IO.inspect(map)
    IO.inspect(Enum.join(Enum.map(Tuple.to_list(part1("SHOVEL", map)), &round/1), ","))
  end

  def part1(key, map) do
    a = case Map.get(map, key) do
      {:at, loc} -> loc
      {:from, vec, other} -> vec_add(part1(other, map), vec)
      {:between, first, second} ->
        # a = (second - first) / 2 + first
        vec_add(vec_mul(part1(first, map), 0.5), vec_mul(part1(second, map), 0.5))
    end
    IO.inspect([key, "is", a])
    a
  end

  def vec_add({x1, y1}, {x2, y2}) do
    {x1 + x2, y1 + y2}
  end

  def vec_mul({x, y}, m) do
    {x * m, y * m}
  end

  def parse_line(line) do
    case String.split(line, " ") do
      [name, "is", "at", loc] -> {name, {:at, parse_vec(loc)}}
      [name, "is", vec, "from", other] -> {name, {:from, parse_vec(vec), other}}
      [name, "is", "between", first, "and", second] -> {name, {:between, first, second}}
    end
  end

  def parse_vec(vec) do
    case String.split(vec, ",") do
      [x, y] -> {String.to_integer(x), String.to_integer(y)}
    end
  end
end

[filename] = System.argv()
Sol.solve(filename)
