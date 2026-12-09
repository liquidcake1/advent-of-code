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
costs = {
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
	return s .. tostring(cost) .. "\n"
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
local dirs = {}
local D = vec_mt:new(0, 1)
local U = vec_mt:new(0, -1)
local L = vec_mt:new(-1, 0)
local R = vec_mt:new(1, 0)
local all_dirs = {D, U, L, R}
local dir_to_name = {[D] = "D", [U] = "U", [L] = "L", [R] = "R"}
local reverse = {[L] = R, [R] = L, [D] = U, [U] = D}
dirs["F"] = {[D] = U, [R] = L}
dirs["7"] = {[D] = U, [L] = R}
dirs["L"] = {[U] = D, [R] = L}
dirs["J"] = {[U] = D, [L] = R}
dirs["-"] = {[R] = L, [L] = R}
dirs["|"] = {[U] = D, [D] = U}
dirs["#"] = {}
dirs["."] = {}
local dirs_to_sym = {
	DU = "|",
	DL = "7",
	DR = "F",
	UL = "J",
	UR = "L",
	LR = "-",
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
while queue[1] ~= nil do
	item = table.remove(queue)
	loc = input[item]
	if loc == "." then
		local my_dirs = ""
		for _, vec in ipairs(all_dirs) do
			if input_dirs(item + vec)[reverse[vec]] then
				my_dirs = my_dirs .. dir_to_name[vec]
			end
		end
		local my_sym = dirs_to_sym[my_dirs]
		if my_sym == nil then
			my_dirs = ""
			for _, vec in ipairs(all_dirs) do
				sym = input[item + vec]
				if sym ~= "." and (sym == nil or sym == "#" or not dirs[sym][reverse[vec]]) then
					my_dirs = my_dirs .. dir_to_name[vec]
				end
			end
			my_sym = ndirs_to_sym[my_dirs]
		end
		if my_sym ~= nil then
			input[item] = my_sym
			for _, vec in ipairs(all_dirs) do
				push(item + vec)
			end
		end
	end
end
function cost(grid)
end
print(input)
