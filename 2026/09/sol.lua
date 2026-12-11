local input = {}
local input_mt = {}
setmetatable(input, input_mt)
local size = 0
function string:split()
	local s = {}
	for c in self:gmatch(".") do
		table.insert(s, c)
	end
	return s
end
while true do
	local line
	line = io.stdin:read()
	if line == nil then break end
	line = line:gsub("\n", "")
	table.insert(input, line:split())
	size = size + 1
end
function input_mt:__index(vec)
	if type(vec) ~= "table" then return nil end
	local rowvals = self[vec[2]]
	if rowvals == nil then return nil end
	return rowvals[vec[1]]
end
function input_mt:__newindex(vec, val)
	if type(vec) ~= "table" then return nil end
	local rowvals = self[vec[2]]
	if rowvals == nil then return nil end
	rowvals[vec[1]] = val
end
local costs = {
	["|"] = 2,
	["-"] = 3,
	["F"] = 5,
	["7"] = 7,
	["L"] = 11,
	["J"] = 13,
}
function input_mt:__tostring()
	local s = ""
	local cost = 0
	for row, rowvals in ipairs(self) do
		for col, val in ipairs(rowvals) do
			local cost_factor = (col - 1) * 1000 + row
			if costs[val] ~= nil then
				cost = cost + cost_factor * costs[val]
			end
			s = s .. val
		end
		s = s .. "\n"
	end
	return "\n" .. s .. "\nCost: " .. tostring(cost)
end
local vec_mt = {}
function vec_mt:new(col, row)
	return setmetatable({col, row}, self)
end
function vec_mt:__add(other)
	return vec_mt:new(self[1] + other[1], self[2] + other[2])
end
function vec_mt:__tostring()
	return "(" .. tostring(self[1]) .. "," .. tostring(self[2]) .. ")"
end
function vec_mt:__eq(other)
	return self[1] == other[1] and self[2] == other[2]
end
local D = vec_mt:new(0, 1)
local U = vec_mt:new(0, -1)
local L = vec_mt:new(-1, 0)
local R = vec_mt:new(1, 0)
local all_dirs = {D, U, L, R}
local dir_to_name = {[D] = "D", [U] = "U", [L] = "L", [R] = "R"}
local reverse = {[L] = R, [R] = L, [D] = U, [U] = D}
local dirs = {}
dirs["F"] = {[D] = U, [R] = L}
dirs["7"] = {[D] = U, [L] = R}
dirs["L"] = {[U] = D, [R] = L}
dirs["J"] = {[U] = D, [L] = R}
dirs["-"] = {[R] = L, [L] = R}
dirs["|"] = {[U] = D, [D] = U}
dirs["^"] = {[U] = D, [D] = U, [R] = L, [L] = R}
dirs["v"] = dirs["^"]
dirs["<"] = dirs["^"]
dirs[">"] = dirs["^"]
dirs["#"] = {}
dirs["."] = dirs["^"]
local forced_dirs = {}
forced_dirs["F"] = {[D] = U, [R] = L}
forced_dirs["7"] = {[D] = U, [L] = R}
forced_dirs["L"] = {[U] = D, [R] = L}
forced_dirs["J"] = {[U] = D, [L] = R}
forced_dirs["-"] = {[R] = L, [L] = R}
forced_dirs["|"] = {[U] = D, [D] = U}
forced_dirs["^"] = {[U] = D}
forced_dirs["v"] = {[D] = U}
forced_dirs["<"] = {[L] = R}
forced_dirs[">"] = {[R] = L}
forced_dirs["#"] = {}
forced_dirs["."] = {}
local dirs_to_sym = {
	DU = "|",
	DL = "7",
	DR = "F",
	UL = "J",
	UR = "L",
	LR = "-",
	UD = "|",
	LD = "7",
	RD = "F",
	LU = "J",
	RU = "L",
	RL = "-",
	U = "^",
	D = "v",
	L = "<",
	R = ">",
}
local ndirs_to_sym = {
	DU = "-",
	DL = "L",
	DR = "J",
	UL = "F",
	UR = "7",
	LR = "|",
}
local queue = {}
function push(i, j)
	if type(i) == "table" then
		j = i[2]
		i = i[1]
	end
	if i < 1 or i > size or j < 1 or j > size then
		return
	end
	table.insert(queue, vec_mt:new(i, j))
end
push(1, 1)
push(1, size)
push(size, 1)
push(size, size)
for row, rowvals in ipairs(input) do
	for col, val in ipairs(rowvals) do
		if val ~= "." then
			push(col - 1, row)
			push(col + 1, row)
			push(col, row - 1)
			push(col, row + 1)
		end
	end
end
function input_dirs(vec)
	local val = input[vec]
	if val == nil then return {} end
	return dirs[val]
end
local free_syms = ".<>^v"
while queue[1] ~= nil do
	item = table.remove(queue)
	loc = input[item]
	local log = (item == vec_mt:new(6, 10))
	if free_syms:find(loc, 1, 1) then
		local my_dirs = ""
		for _, vec in ipairs(all_dirs) do
			sym = input[item + vec]
			if sym ~= nil and forced_dirs[sym][reverse[vec]] then
				my_dirs = my_dirs .. dir_to_name[vec]
			end
		end
		local my_sym = dirs_to_sym[my_dirs]
		local found_forced = true
		if my_sym == nil or free_syms:find(my_sym, 1, 1) then
			found_forced = false
			my_dirs = ""
			for _, vec in ipairs(all_dirs) do
				sym = input[item + vec]
				if sym == nil or not dirs[sym][reverse[vec]] then
					my_dirs = my_dirs .. dir_to_name[vec]
				end
			end
			local maybe = ndirs_to_sym[my_dirs]
			if maybe ~= nil then
				my_sym = maybe
			end
		end
		if my_sym ~= nil and my_sym ~= loc then
			input[item] = my_sym
			for _, vec in ipairs(all_dirs) do
				push(item + vec)
			end
		end
	end
end
print(input)
dirs["^"] = {[D] = U, [R] = L, [L] = R}
dirs["v"] = {[U] = D, [R] = L, [L] = R}
dirs["<"] = {[U] = D, [D] = U, [R] = L}
dirs[">"] = {[U] = D, [D] = U, [L] = R}
dirs["#"] = {}
dirs["."] = {[U] = D, [D] = U, [R] = L, [L] = R}

local other_end = {}  -- vec -> vec, loop ends
for row, _ in ipairs(input) do
	local rowvals = {}
	for col, val in ipairs(rowvals) do
		rowvals[col] = nil
	end
	other_end[row] = rowvals
end
local other_end_mt = {
	__index = input_mt.__index,
	__newindex = input_mt.__newindex,
}
setmetatable(other_end, other_end_mt)
local loop_count = 0

function are_ends_same_loop(vec1, vec2)
	return other_end[vec1] == vec2
end

function join_ends(vec1, vec2)
	local other1 = other_end[vec1]
	if other1 == vec2 then
		-- TODO except at the end!!
		print("joining", vec1, vec2, "other ends", other_end[vec1], other_end[vec2])
		error("Tried to join a loop to itself!")
	end
	local other2 = other_end[vec2]
	other_end[vec1] = "done"
	other_end[vec2] = "done"
	other_end[other1] = other2
	other_end[other2] = other1
	--print("joined", vec1, vec2, "now", other1, other2)
	loop_count = loop_count - 1
end



-- OK, so what do we do now?
-- 1. Find all loop ends.

-- 1a. Label all symbols as own endpoints.
-- 1b. Queue all endpoints.
for row, rowvals in ipairs(input) do
	for col, val in ipairs(rowvals) do
		if val ~= "." and val ~= "#" then
			local vec = vec_mt:new(col, row)
			push(vec)
			other_end[vec] = vec
			loop_count = loop_count + 1
		end
	end
end

-- 1c. Find all endpoints which point to other endpoints and link them.
while true do
	while queue[1] ~= nil do
		local item = table.remove(queue)
		local my_dirs = ""
		local loc = input[item]
		if free_syms:find(loc, 1, 1) then
			local my_dirs = ""
			for _, vec in ipairs(all_dirs) do
				sym = input[item + vec]
				if sym ~= nil and forced_dirs[sym][reverse[vec]] then
					my_dirs = my_dirs .. dir_to_name[vec]
				end
			end
			local my_sym = dirs_to_sym[my_dirs]
			local found_forced = true
			if my_sym == nil or free_syms:find(my_sym, 1, 1) then
				found_forced = false
				my_dirs = ""
				for _, vec in ipairs(all_dirs) do
					sym = input[item + vec]
					if sym == nil or not dirs[sym][reverse[vec]] then
						my_dirs = my_dirs .. dir_to_name[vec]
					end
				end
				local maybe = ndirs_to_sym[my_dirs]
				if maybe ~= nil then
					my_sym = maybe
				end
			end
			if my_sym ~= nil and my_sym ~= loc then
				print(item, loc, "->", my_sym, "(copy of part 1)")
				input[item] = my_sym
				if other_end[item] == nil then
					other_end[item] = item
				end
				for _, vec in ipairs(all_dirs) do
					push(item + vec)
				end
			end
		end
		local my_sym = input[item]
		for vec, _reversed in pairs(forced_dirs[my_sym]) do
			my_dirs = my_dirs .. dir_to_name[vec]
			if other_end[item + vec] ~= nil and other_end[item] ~= nil and other_end[item] ~= "done" and other_end[item + vec] ~= "done" and other_end[item + vec] ~= item then
				join_ends(item + vec, item)
				push(item + vec)
				for _, vec in ipairs(all_dirs) do
					push(item + vec)
				end
			end
		end
		--my_dirs = ""
		local forced_dirs = my_dirs
		if my_sym == nil or free_syms:find(my_sym, 1, 1) then
			for vec, _reverse in pairs(dirs[my_sym]) do
				sym = input[item + vec]
				if sym ~= nil and dirs[sym][reverse[vec]] and other_end[item + vec] ~= item then
					my_dirs = my_dirs .. dir_to_name[vec]
				end
			end
			local maybe = dirs_to_sym[my_dirs]
			if maybe ~= nil and maybe ~= my_sym then
				print(item, loc, "->", my_sym)
				input[item] = maybe
				if other_end[item] == nil then
					other_end[item] = item
				end
				for _, vec in ipairs(all_dirs) do
					push(item + vec)
				end
			end
		end

	end
	local free = 0
	for row, rowvals in ipairs(input) do
		for col, val in ipairs(rowvals) do
			local item = vec_mt:new(col, row)
			local my_sym = input[item]
			if free_syms:find(my_sym, 1, 1) then
				push(item)
				free = free + 1
			end
		end
	end
	if free == 0 then
		break
	end

	print("Free:", free)
	print(input)
end

print(input)
for row, rowvals in pairs(other_end) do
	for col, val in pairs(rowvals) do
		if val ~= nil then
			--print(val, "is connected to", vec_mt:new(col, row))
		end
	end
end

-- 8697820342 too low

-- At this point, exactly the arrow symbols have endpoints.

-- 2. Queue all ^<>v cells.
-- 3. Loop: If all but 1 dir either is illegal or must connect the same graph, pick that. Propagate and queue neighbours. Connect any newly-connected subgraphs. Queue the new endpoints
