module {
  func.func @calculate() -> i32 {
    %v0 = arith.constant 10 : i32
    %v1 = arith.constant 5 : i32
    %v2 = arith.constant 2 : i32
    %v3 = arith.muli %v1, %v2 : i32
    %v4 = arith.addi %v0, %v3 : i32
    func.return %v4 : i32
  }
}
