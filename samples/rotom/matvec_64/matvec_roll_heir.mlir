module {
  func.func @matvec_roll(
      %matrix: tensor<64x64xf32>,
      %vector: tensor<64xf32> {secret.secret}
  ) -> tensor<64xf32> {

    %init = arith.constant dense<0.0> : tensor<64xf32>

    %result = linalg.matvec
        ins(%matrix, %vector : tensor<64x64xf32>, tensor<64xf32>)
        outs(%init : tensor<64xf32>)
        -> tensor<64xf32>

    return %result : tensor<64xf32>
  }
}