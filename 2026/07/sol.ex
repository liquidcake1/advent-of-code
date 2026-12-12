# Algorithm:
# * Unknowns = {X}
# * pick rule involving unknown Y
# * if rule is loc, update locs, delete Y, done
# * if rule is from, Z, replace Y with (Z+v) everywhere, delete Y, add Z to unknown, done
# * if rule is between A, B, replace Y with between(A,B) everywhere, delete Y, add A,B to unknown, done
# X = f(Y, Z)

# unknowns_queue
# graph is map id -> name
# 
# explore_one(q, rules, locs, graph)

defmodule Sol do
  def solve(filename) do
    contents = File.read!(filename)
    lines = String.split(contents, "\n", [{:trim, true}])
    parsed = Enum.map(lines, &Sol.parse_line/1)
    rules = List.foldl(parsed, %{}, fn val, acc -> Map.merge(acc, val, fn _, a, b -> a ++ b end) end)
    locs = Map.new((for {key, key_rules} <- Map.to_list(rules), {:at, loc} <- key_rules, do: {key, loc}))
    queue = :queue.from_list(Map.keys(locs))
    #froms = (for {key, key_rules} <- Map.to_list(rules), do: {key, Enum.filter(key_rules, fn {:from, _, _} -> true; _ -> false end)})
    #bets = (for {key, key_rules} <- Map.to_list(rules), do: {key, Enum.filter(key_rules, fn {:between, _, _} -> true; {:doubles, _, _} -> true; _ -> false end)})
    #extras = (for {key, kfroms} <- froms, {k2, kbets} <- bets, from <- kfroms, bet <- kbets, key == k2, do: infer_from(key, from, bet))
    extras = (for {key, kfroms} <- Map.to_list(rules), {k2, kbets} <- Map.to_list(rules), from <- kfroms, bet <- kbets, key == k2, do: infer_from(key, from, bet))
    rules = List.foldl(extras, rules, fn val, acc -> Map.merge(acc, val, fn _, a, b -> a ++ b end) end)
    #IO.inspect(extra_rules)
    rules = List.foldl(extras, rules, fn val, acc -> Map.merge(acc, val, fn _, a, b -> a ++ b end) end)
    reversed_rules = List.foldl(
      Map.to_list(rules),
      %{},
      fn {key, key_rules}, acc ->
        Map.merge(
          acc,
          Map.new((for key_rule <- key_rules, do: {key_rule, [key]})),
          fn _, a, b -> a ++ b end
        )
      end
    )
    bound_rules = (for {_rule, [key1, key2]} <- reversed_rules, nrule <- [{key1, {:from, {0, 0}, key2}}, {key2, {:from, {0, 0}, key1}}], do: nrule)
    #IO.inspect(["bound_rules", bound_rules])
    rules = List.foldl(bound_rules, rules, fn {key, rule}, acc -> Map.update(acc, key, [rule], fn old -> [rule|old] end) end)
    #IO.inspect(["after_bound", rules])
    # TODO Print remaining rules?!?!?!
    rules = infer_parallel_between(rules)
    locs = explore(queue, locs, rules)
    remaining_rules = List.foldl(Map.keys(locs), rules, fn key, acc -> Map.delete(acc, key) end)
    colinear(rules, %{})
    (for x <- Enum.sort(locs), do: IO.inspect(["loc", x]))
    IO.inspect(Kernel.map_size(locs))
    IO.inspect(Map.get(locs, "SHOVEL"))
    IO.inspect(Map.get(locs, "X"))
  end

  def colinear(rules, canonical) do
    pmaps = (
      for {key, key_rules} <- rules,
        {:multiplies, _, first, second} <- key_rules,
        pair <- pairs_mappings(key, first, second),
      do: pair
    )
    #IO.inspect(["X", Map.get(rules, "X")])
    #(for x <- Enum.sort(pmaps), do: IO.inspect(x))
    pair_to_keys = List.foldl(
      pmaps,
      %{},
      fn {pair, key}, acc ->
        {a, b} = pair
        Map.update(
          acc,
          pair,
          MapSet.new([a, b, key]),
          fn old -> MapSet.put(old, key) end
        )
      end
    )
    (for s <- Map.values(pair_to_keys), MapSet.size(s) >= 4, do: IO.inspect(find_third_rules(s, rules)))
    #(for x <- Enum.sort(Map.to_list(pair_to_keys)), do: IO.inspect(x))
  end

  def find_third_rules(s, rules) do
    #(for x <- s, do: IO.inspect({x, Map.get(rules, x)}))
    (for x <- s, y <- s, z <- s, w <- s, rulex = {:multiplies, fx, y1, z1} <- Map.get(rules, x), rulew = {:multiplies, fw, y2, z2} <- Map.get(rules, w), w != x, w != y, w != z, z != y, x != z, x != y, y2 == y, y1 == y, z1 == z, z2 == z, do: {w, {:multiplies, (fw - 1) / (fx - 1), z, x}, rulex, rulew})

    # PFBJFP is between SDRMWQ and THCS
    # PFBJFP is between THCS and VNVSD
    # THCS PFBJFP VNVSD=SDRMWQ
  end

  # TODO I was looking at the graph and found "parallel triples"
  # A is between B and C
  # D is v from B
  # C is -v from E
  # F is between D and F
  # If A is known, F is known. We don't support that.

  def pairs_mappings(a, b, c) do
    [
      {{min(a, b), max(a, b)}, c},
      {{min(a, c), max(a, c)}, b},
      {{min(b, c), max(b, c)}, a},
    ]
  end

  def explore_colinear([{a, b}|rest], pair_to_keys, out) do
    explore_colinear(
      rest,
      pair_to_keys,
      Map.put(out, {a, b}, explore_colinear_([{a, b}], pair_to_keys, MapSet.new([a, b])))
    )
  end

  def explore_colinear_([], _pair_to_keys, acc) do
    acc
  end
  def explore_colinear_([pair|rest], pair_to_keys, acc) do
    case Map.get(pair_to_keys, pair) do
      nil -> explore_colinear_(rest, pair_to_keys, acc)
      keys ->
        acc = MapSet.union(acc, keys)
        explore_colinear_(
          (for key <- keys, x <- acc, do: {min(key, x), max(key, x)}) ++ rest,
          pair_to_keys,
          acc
        )
    end
  end

  def explore(q, locs, rules) do
    case :queue.out(q) do
      {{:value, key}, q} ->
        key_rules = Map.get(rules, key)
        found = explore_rules(key_rules, key, Map.get(locs, key), locs)
        found = Enum.filter(found, fn {k, _} -> !Map.has_key?(locs, k) end)
        q = List.foldl(found, q, fn {k, _}, q -> :queue.in(k, q) end)
        locs = List.foldl(found, locs, fn {k, v}, locs -> Map.put(locs, k, v) end)
        #IO.inspect([key, found, key_rules, Kernel.map_size(locs), :queue.len(q)])
        explore(q, locs, rules)
      {:empty, _} ->
        locs
    end
  end

  def explore_rules([], _, _, _) do
    []
  end
  def explore_rules([rule|rules], key, val, locs) do
    #IO.inspect(["explore_rules", rule, key, val])
    explore_rule(rule, val, locs) ++ explore_rules(rules, key, val, locs)
  end

  def explore_rule({:at, _}, _, _) do
    []
  end
  def explore_rule({:from, vec, other}, value, _locs) do
    [{other, vec_add(value, vec_mul(vec, -1))}]
  end
  def explore_rule({:multiplies, factor, first, second}, value, locs) do
    case {Map.get(locs, first), Map.get(locs, second)} do
      {nil, nil} -> []
      {{_, _}, {_, _}} -> []
      {firstv, nil} ->
        # key = (second - first) * factor + first  # {key, {:multiplies, factor, first, second}}
        # key is between first and second, so second is double first -> key
        # second * -factor = first * (1 - factor) - key
        # second = first * (factor - 1) / factor + key / factor
        [{second, vec_add(vec_mul(firstv, (factor - 1) / factor), vec_mul(value, 1 / factor))}]
      {nil, secondv} ->
        # key = (second - first) * factor + first  # {key, {:multiplies, factor, first, second}}
        # -(-factor + 1) * first = second * factor - key
        # (factor - 1) * first = second * factor - key
        # first = second * factor / (factor - 1) - key / (factor - 1)
        # first = second * factor / (factor - 1) + key / (1 - factor)
        [{first, vec_add(vec_mul(secondv, factor / (factor - 1)), vec_mul(value, 1 / (1 - factor)))}]
    end
  end

  def vec_add({x1, y1}, {x2, y2}) do
    {x1 + x2, y1 + y2}
  end

  def vec_mul({x, y}, m) do
    {x * m, y * m}
  end

  def parse_line(line) do
    case String.split(line, " ") do
      [name, "is", "at", loc] -> %{name => [{:at, parse_vec(loc)}]}
      [name, "is", vec, "from", other] ->
        v = parse_vec(vec)
        %{name => [{:from, v, other}], other => [{:from, vec_mul(v, -1), name}]}
      [name, "is", "between", first, "and", second] ->
        # name = (second - first) * 0.5 + first  # {name, {:multiplies, 0.5, first, second}}
        # second = (first - name) * -1 + name # {second, {:multiplies, -1, name, first}}
        # second = (name - first) * 2 + first # {second, {:multiplies, 2, first, name}}
        %{
          name => [{:multiplies, 0.5, first, second}, {:multiplies, 0.5, second, first}],
          first => [{:multiplies, 2, second, name}, {:multiplies, -1, name, second}],
          second => [{:multiplies, 2, first, name}, {:multiplies, -1, name, first}],
        }
    end
  end

  def infer_from(key, {:multiplies, factor, other, third}, {:multiplies, factor, other, fourth}) when third != fourth do
    IO.inspect([third, fourth])
    %{
      third => [{:from, {0,0}, fourth}],
      fourth => [{:from, {0,0}, third}],
    }
  end
  # key = f * (other - third) + third
  # key = f * (fourth - other) + other
  def infer_from(key, {:multiplies, factor, third, other}, {:multiplies, nfactor, other, fourth}) when nfactor == -factor do
    IO.inspect(key)
    %{
      third => [{:from, {0,0}, fourth}],
      fourth => [{:from, {0,0}, third}],
    }
  end
  def infer_from(key, {:from, v, other}, {:multiplies, factor, other, third}) do
    # third key <v- other
    # key = other + v
    # key = (third - other) * factor + other
    #     = (third - key + v) * factor + key - v
    #     = third * factor + key * (1 - factor) + v * (factor - 1)
    # -third * factor = -key + key * (1 - factor) + v * (factor - 1)
    # -third * factor = key * -factor + v * (factor - 1)
    # third = key + v * (1 - factor) / factor
    #
    # other + v = (third - other) * factor + other
    #           = third * factor - other * factor + other
    # -third * factor = -other - v - other * factor + other
    #                 = -v - other * factor
    # third = v / factor + other
    #           = third * factor + key * (1 - factor) + v * (factor - 1)
    # -third * factor = -key + key * (1 - factor) + v * (factor - 1)
    # -third * factor = key * -factor + v * (factor - 1)
    # third = key + v * (1 - factor) / factor

    # key = (other + third) / 2
    # other + v = (other + third) / 2
    # 2other + 2v = other + third
    # other = third - 2v

    # THE INFERENCE NEVER TRIGGERS. MY SOUL.
    ret = %{
      third => [
        {:from, v * (1 - factor) / factor, key},
        {:from, v / factor, other},
      ],
      key => [{:from, v * (factor - 1) / factor, third}],
      other => [{:from, -v / factor, third}],
    }
    IO.inspect(["infer multiplies", key, {:from, v, other}, {:multiplies, factor, other, third}, ret])
    ret
  end
  def infer_from(_, _, _) do
    %{}
  end

  # a, {multiplies, F, b, c} ; d, {multiplies, F, e, f} ; X, {from, v, Y} ; W, {from, v, U}   (X, Y hold same pos as W, U in prev rules) --> Z, {from, v, V}
  # for pairs {X, {:from, v, U}}, {Y, {:from, v, V}}, look for {X, {:multiplies, f, Y, Z}} and {U, {:multiplies, f, V, W}}, and add {Z, {:from, v, W}} (and reverse) 
  def infer_parallel_between(rules) do
    rules_by_v_l = (for {from, from_rules} <- Map.to_list(rules),
      {:from, v, dest} <- from_rules,
      do: {v, {from, dest}}
    )
    # v -> list({from, {:from, v, dest}})
    rules_by_v = List.foldl(rules_by_v_l, %{}, fn {key, rule}, acc -> Map.update(acc, key, MapSet.new([rule]), fn old -> MapSet.put(old, rule) end) end)
    new_rules = (for {vec, vpairs} <- Map.to_list(rules_by_v),
      pair1 <- vpairs,
      pair2 <- vpairs,
      pair1 != pair2,
      new_rule <- infer_parallel_between(rules, vec, pair1, pair2),
      do: new_rule
    )
    List.foldl(new_rules, rules, fn {key, rule}, acc -> Map.update(acc, key, [rule], fn old -> [rule|old] end) end)
  end

  def infer_parallel_between(rules, vec, {x, u}, {y, v}) do
    (for {:multiplies, fac1, y1, z} <- Map.get(rules, x),
      y1 == y,
      {:multiplies, fac2, v1, w} <- Map.get(rules, u),
      v1 == v,
      do: {z, {:from, vec, w}}
    )
  end

  def parse_vec(vec) do
    case String.split(vec, ",") do
      [x, y] -> {String.to_integer(x), String.to_integer(y)}
    end
  end
end

[filename] = System.argv()
Sol.solve(filename)
