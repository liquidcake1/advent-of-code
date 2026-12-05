use std.prelude.*;
use std.collections.OrdSet;
use std.collections.Queue;
# print("foo") doesn't work; ty_shape &str != Ast
let input = std.fs.read_file(std.sys.argv_at(1)); 
String.replace_all_owned(String.as_str(&input), .old = "\n", .new = "");
dbg.print(&input);

const Button = newtype (
  | :Digit (UInt32)
  | :Mult (UInt32)
  | :Div (UInt32)
  | :Transliteration ({Char, Char})
  | :Octal
  | :Backspace
);

const Pair_ = newtype (
  | :Pair ({UInt32, UInt32})
);

const parse_button = (s :: &str) -> Button => (
  let s = String.trim(s);
  if String.at(s, 0) != '[' then panic("Not a button");
  if String.substring_from(s, 1) == "bksp]" then
    :Backspace
  else if String.substring_from(s, 1) == "oct]" then
    :Octal
  else if String.at(s, 2) == ']' then
    :Digit (String.substring(s, 1, 1) |> parse)
  else if String.at(s, 1) == '*' then
    :Mult (String.substring(s, 2, 1) |> parse)
  else if String.at(s, 1) == '/' then
    :Div (String.substring(s, 2, 1) |> parse)
  else if String.substring(s, 2, 2) == "->" then
    :Transliteration ({String.at(s, 1), String.at(s, 4)})
  else panic(s)
);

const to_octal = (mut x :: UInt32) -> UInt32 => (
  let mut a = 0;
  let mut mul = 1;
  loop (
    a += (x % 8) * mul;
    x /= 8;
    if x == 0 then break;
    mul *= 10;
  );
  a
);

const press_button = (x :: UInt32, b :: Button) -> UInt32 => (
  match b with (
    | :Digit (a) => 10 * x + a
    | :Mult (a) => x * a
    | :Div (a) => x / a
    | :Transliteration ({ac, bc}) => (
      let mut s = to_string(x);
      let out = String.replace_all_owned(String.as_str(&s), .old = String.as_str(&to_string(ac)), .new = String.as_str(&to_string(bc)));
      String.as_str(&out) |> parse
    )
    | :Octal => to_octal(x)
    | :Backspace => x / 10
  )
);

let mut buttons = ArrayList.new();
for range in String.split(&input |> as_str, ' ') do (
  let button = parse_button(range);
  ArrayList.push_back(&mut buttons, button);
);

let init :: UInt32 = 0;

let mut poss = OrdSet.new();
let limit :: UInt32 = 3;

let mut q :: Queue.t[Pair_] = Queue.new();
let mut part1 = 0;
let mut part2 = 0;
const dfs = (init :: UInt32, limit :: UInt32, poss :: &mut OrdSet.t[UInt32]) => (
Queue.push(&mut q, :Pair({init, 0}));
loop (
  if Queue.length(&q) == 0 then break;
  let :Pair({x, l}) = Queue.pop(&mut q);
  if not OrdSet.contains(&poss^, &x) and x < 10000 then (
    OrdSet.add(poss, x);
    if l <= limit then (part1 += x);
    part2 += x;
    for &button in ArrayList.iter(&buttons) do (
      Queue.push(&mut q, :Pair({press_button(x, button), l + 1}));
    )
  )
)
);
# Fatal error: exception Failure("File \"src/transpiler/c/kast_transpiler_c.ml\", line 2234, characters 41-48")
dfs(init, limit, &mut poss);

dbg.print(part1);
dbg.print(part2);
