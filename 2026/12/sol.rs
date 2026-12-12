use std::env;
use std::fs;
//use std::cmp::Ordering;
use std::collections::BinaryHeap;
use std::collections::VecDeque;
use std::collections::HashMap;

/*#[derive(Copy, Clone, Eq, PartialEq)]
struct State {
    path_len: usize,
    position: (usize, usize),
}*/

/*impl Ord for State {
    fn cmp(&self, other: &Self) -> Ordering {
        // Notice that the we flip the ordering on costs.
        // In case of a tie we compare positions - this step is necessary
        // to make implementations of `PartialEq` and `Ord` consistent.
        other.path_len.cmp(&self.path_len)
            .then_with(|| self.position.cmp(&other.position))
    }
}
impl PartialOrd for State {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}*/

    //let coords: Vec<(usize, usize)> = lines.iter().map(parse_line).collect();
    //fn parse_line(line: &&str) -> (usize, usize) {
//    let ints: Vec<usize> = line.split(",").map(|x| x.parse::<usize>().unwrap()).collect();
    //    (ints[0], ints[1])
    //}
        
    //    let mut heap = BinaryHeap::new();
    //    heap.push(State { path_len: 0, position: (0, 0) });
    //                        heap.push(State{ path_len: path_len + 1, position: (newx.try_into().unwrap(), newy.try_into().unwrap())});
    //    while let Some(State { path_len, position }) = heap.pop() {
    //println!("Lines:\n{:?}", lines);
    //fn dijk(bests: &mut Vec<Vec<usize>>, grid: &Vec<Vec<bool>>) {
    //    while let Some(State { path_len, position }) = heap.pop() {

type Coord = (i64, i64);

#[derive(Copy, Debug, Clone, Eq, PartialEq, Hash)]
enum Edge {
    Left = 0,
    Right = 1,
    Top = 2,
    Bottom = 3,
}
use Edge::*;

type EdgeCoord = (Edge, i64);

type Paths = HashMap<EdgeCoord, Vec<(EdgeCoord, i64)>>;

#[derive(Debug, Clone, Eq, PartialEq)]
struct State {
    name: char,
    // Could be Vec<[u8]> exc
    recursive: Vec<Vec<char>>,
    // We could use this, but I don't understand how to specify the lifetime of the owner of the
    // slice. (Also bytes render as numbers in debug which is ugly.)
    //recursive_bytes: Vec<&[u8]>,
    paths: Paths,
}

fn main() {
    let args: Vec<String> = env::args().collect();
    let contents = fs::read_to_string(&args[1])
        .expect("Something went wrong reading the file");

    let parsed: Vec<State> = contents.split("\n\n\n").map(parse_room).collect();
    let mut by_name: HashMap<char, State> = parsed.iter().map(|x| (x.name.clone(), x.clone())).collect();
    let mut round = 0;
    let mut scale = 19;
    while round < 9 {
        round += 1;
        scale *= 19;
        //println!("");
        //println!("ROUND {}", round);
        //println!("");
        by_name = run_round(by_name, scale);
    }
    println!("Part 1: {:?}", by_name.get(&'T').unwrap().paths.iter().filter(|((edge, _x), _)| *edge == Top).map(|((_edge, _x), l)| l).collect::<Vec<_>>()[0][0].1)
    // Can't work out how to pass lifetime of State out here!?
    //let by_name : HashMap<&String, State> = contents.split("\n\n\n").map(parse_room).map(|x| (&x.name, x)).collect();
    //println!("{:?}", by_name);
}

fn run_round(by_name: HashMap<char, State>, scale : i64) -> HashMap<char, State> {
    by_name.iter().map(|(name, state)| (name.clone(), run_round_room(&by_name, scale, state))).collect()
}

fn run_round_room(by_name: &HashMap<char, State>, scale : i64, state: &State) -> State {
    //println!("Name: {:?}", state.name);
    let new_paths : Vec<Vec<Paths>> = state.recursive.iter().map(
        |row| row.iter().map(
            |name| by_name.get(&name).unwrap().paths.clone()
        ).collect()
    ).collect();
    State{
        name: state.name.clone(),
        recursive: state.recursive.clone(),
        paths: solve(new_paths, scale),
    }
}

fn parse_room(text: &str) -> State {
    // x.strip_suffix("\n").unwrap_or(x) !?!
    let bits : Vec<&str> = text.strip_suffix("\n").unwrap_or(text).split("\n\n").collect();
    // We could use Vec<&[u8]>, but Rust insists these are numbers; char is a unicode type. Poop.
    // [u8] is an array, this is real and owns its values.
    // &[u8] is a slice. This is a _type_, not a pointer, and does not own.
    // let recursive_s_slices : Vec<&[u8]> = bits[1].split("\n").map(|s| s.as_bytes()).collect();
    let recursive : Vec<Vec<char>> = bits[1].split("\n").map(|s| s.chars().collect()).collect();
    let mundane : Vec<Vec<bool>> = bits[2].split("\n").map(|s| s.chars().map(|c| c == '.').collect()).collect();
    let no_paths : Paths = HashMap::new();
    let mut all_paths : Paths = HashMap::new();
    for edge1 in [Left, Right, Top, Bottom] {
        let mut my_out = Vec::new();
        for edge2 in [Left, Right, Top, Bottom] {
                // Really?! Cloning an _integer_?!
                my_out.push(((edge2, 0), 0));
        }
        all_paths.insert((edge1, 0), my_out);
    }
    let mundane_paths : Vec<Vec<Paths>> = mundane.iter().map(|row| row.iter().map(|passable| if *passable { all_paths.clone() } else { no_paths.clone() }).collect()).collect();
    //println!("{:?}", bits[0]);
    //println!("{:?}", mundane_paths);
    State{
        name: bits[0][6..7].chars().next().unwrap(),
        recursive: recursive,
        paths: solve(mundane_paths, 1),
    }
}

// scale is the size of the _inner_ cells
// scale is multiplied by size each round, and starts at 1 (each cell is 1x1)
fn solve(input : Vec<Vec<Paths>>, scale : i64) -> Paths {
    let mut holes : VecDeque<EdgeCoord> = VecDeque::new();
    let size : i64 = input.len() as i64;
    //println!("{:?}", size);
    for outer_x in 0..size {
        for edge in [Left, Top, Right, Bottom] {
            let outer_coord = edge_coord(edge, outer_x, size);
            for (inner_edge, inner_x) in input[outer_coord.0 as usize][outer_coord.1 as usize].keys() {
                if *inner_edge != edge {
                    // We loop all inner edge holes here, so finding a wrong one is normal 3/4 times...
                    continue;
                }
                //println!("Hole at {:?} {:?} {} * {} + {}", edge, outer_coord, outer_x, scale, inner_x);
                holes.push_back((edge, outer_x * scale + inner_x));
            }
        }
    }
    // Run Dijkstra to all holes
    let mut ret : Paths = HashMap::new();
    for hole in holes {
        //println!("Hole: {:?}", hole);
        let (edge, x) = hole;
        let start = edge_coord(edge, x, scale * size);
        //println!("Start: {:?}", start);
        // full coords
        let mut queue : BinaryHeap<(i64, Coord)> = BinaryHeap::new();
        // full coords
        let mut visited : HashMap<Coord, i64> = HashMap::new();
        queue.push((0, start));
        // Apparently not allowed: for (weight, coord) in &mut queue {
        while queue.len() > 0 {
            let (weight, coord) = queue.pop().unwrap();
            //println!("Dequeuing {:?} {:?}", weight, coord);
            if visited.contains_key(&coord) {
                //println!("Visited");
                continue;
            }
            visited.insert(coord, -weight); 
            // We have an output of a previous cell, need to:
            // * Find outputs of neighbours.
            // * If output is edge, record in ret.
            // * Else queue output "+ 1"
            let (outer, inner) = full_to_outer_inner(coord, scale);
            let cell_paths = &input[outer.0 as usize][outer.1 as usize];
            if !cell_paths.contains_key(&inner) {
                //println!("No paths at {:?}", outer);
                continue;
            }
            for ((out_edge, out_x), cost) in cell_paths.get(&inner).unwrap() {
                //println!("Found path to {:?} {:?}, cost {}", out_edge, out_x, cost);
                let inner_out = edge_coord(*out_edge, *out_x, scale);
                let full_out = combine_to_full(outer, inner_out, scale);
                let next_in = in_edge_dir(*out_edge, full_out);
                if !in_bounds(next_in, scale * size) {
                    if weight == 0 {
                        //println!("(Would queue, but is back to start.)");
                        continue;
                    }
                    // we are a new edge
                    let key = to_edge(full_out, scale * size);
                    //println!("Cost from {:?} to {:?} is {:?}", hole, key, -weight + cost);
                    if !ret.contains_key(&key) {
                        ret.insert(key, Vec::new());
                    }
                    ret.get_mut(&key).unwrap().push((hole, -weight + cost));
                } else {
                    //println!("Queue {:?} with cost {}", next_in, -weight + cost + 1);
                    queue.push((weight - cost - 1, next_in));
                }
            }
        }
    }
    ret
}

fn full_to_outer_inner(coord : Coord, scale : i64) -> (Coord, EdgeCoord) {
    (
        (coord.0 / scale, coord.1 / scale),
        to_edge((coord.0 % scale, coord.1 % scale), scale),
    )
}

fn combine_to_full(outer : Coord, inner : Coord, scale : i64) -> Coord {
    (outer.0 * scale + inner.0, outer.1 * scale + inner.1)
}

fn edge_coord(edge : Edge, x : i64, scale : i64) -> Coord {
    match edge {
        Left => (0, x),
        Right => (scale - 1, x),
        Top => (x, 0),
        Bottom => (x, scale - 1),
    }
}

fn in_edge_dir(edge : Edge, coord : Coord) -> Coord {
    match edge {
        Left => (coord.0 - 1, coord.1),
        Right => (coord.0 + 1, coord.1),
        Top => (coord.0, coord.1 - 1),
        Bottom => (coord.0, coord.1 + 1),
    }
}

fn to_edge(coord : Coord, scale : i64) -> EdgeCoord {
    if coord.0 == 0 {
        (Left, coord.1)
    } else if coord.0 == scale - 1 {
        (Right, coord.1)
    } else if coord.1 == 0 {
        (Top, coord.0)
    } else if coord.1 == scale - 1 {
        (Bottom, coord.0)
    } else {
        panic!("argh {:?} {}", coord, scale)
    }
}

fn in_bounds(coord : Coord, size : i64) -> bool {
    coord.0 >= 0 && coord.0 < size && coord.1 >= 0 && coord.1 < size
}
