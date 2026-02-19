(* stats.ml *)

(* Calculate Mean *)
let mean lst =
  let sum = List.fold_left (+) 0 lst in
  float_of_int sum /. float_of_int (List.length lst)

(* Calculate Median *)
let median lst =
  let sorted = List.sort compare lst in
  let len = List.length sorted in
  let mid = len / 2 in
  if len mod 2 = 0 then
    float_of_int (List.nth sorted (mid - 1) + List.nth sorted mid) /. 2.0
  else
    float_of_int (List.nth sorted mid)

(* Calculate Mode using frequency association list *)
let mode lst =
  (* Helper function to build frequency list *)
  let rec count_freqs acc = function
    | [] -> acc
    | h :: t ->
        let rec update = function
          | [] -> [(h, 1)]
          | (k, v) :: rest when k = h -> (k, v + 1) :: rest
          | item :: rest -> item :: update rest
        in count_freqs (update acc) t
  in
  let freqs = count_freqs [] lst in
  let max_freq = List.fold_left (fun acc (_, c) -> max acc c) 0 freqs in
  (* Filter items matching max frequency and map to just the keys *)
  List.filter (fun (_, c) -> c = max_freq) freqs |> List.map fst ;;

(* Execution *)
let () =
  let data = [4; 1; 2; 2; 3; 4; 4; 5] in
  
  Printf.printf "Mean: %.2f\n" (mean data);
  Printf.printf "Median: %.2f\n" (median data);
  
  let modes = mode data in
  Printf.printf "Mode: ";
  List.iter (Printf.printf "%d ") modes;
  print_newline ()