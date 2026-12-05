# BROKEN!!!!
use std.prelude.*;
use std.collections.OrdSet;
# print("foo") doesn't work; ty_shape &str != Ast
let input = std.fs.read_file(std.sys.argv_at(1)); 
String.replace_all_owned(String.as_str(&input), .old = "\n", .new = "");
dbg.print(&input);

const Button = newtype (
  | :Digit (UInt32)
  | :Mult (UInt32)
  | :Div (UInt32)
  | :Transliteration ({String, String})
  | :Octal
  | :Backspace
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
    :Transliteration ({String.from_str(String.substring(s, 1, 1)), String.from_str(String.substring(s, 4, 1))})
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
    | :Transliteration ({a, b}) => (
      let mut s = to_string(x);
      let out = String.replace_all_owned(String.as_str(&s), .old = String.as_str(&a), .new = String.as_str(&b));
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

const dfs = (x :: UInt32, limit :: UInt32, poss :: &mut OrdSet.t[UInt32]) => (
  @move f => (
  if not OrdSet.contains(&poss^, &x) and limit > 0 then (
    OrdSet.add(poss, x);
    for button in ArrayList.iter(&buttons) do (
      f(press_button(x, button^), limit - 1, poss);
    );
  );
  );
);

let mut poss :: OrdSet.t[UInt32] = OrdSet.new();
OrdSet.add(&mut poss, init);
let limit :: UInt32 = 3;
# Fatal error: exception Failure("File \"src/transpiler/c/kast_transpiler_c.ml\", line 2234, characters 41-48")
# (Matches V_Blocked)
dfs(init, limit, &mut poss);
