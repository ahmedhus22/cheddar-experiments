!cc = !openfhe.crypto_context
!ct = !openfhe.ciphertext
!digit_decomp = !openfhe.digit_decomp
!params = !openfhe.cc_params
!pk = !openfhe.public_key
!pt = !openfhe.plaintext
!sk = !openfhe.private_key
#layout = #tensor_ext.layout<"{ [i0, i1] -> [ct, slot] : i0 = 0 and ct = 0 and (-i1 + slot) mod 64 = 0 and 0 <= i1 <= 63 and 0 <= slot <= 63 }">
#original_type = #tensor_ext.original_type<originalType = tensor<1x64xf32>, layout = #layout>
module attributes {backend.openfhe, scheme.actual_slot_count = 4096 : i64, scheme.ckks, scheme.requested_slot_count = 64 : i64} {
  func.func private @_assign_layout_3500904802717756403(%arg0: tensor<1x64xf32>) -> tensor<1x64xf32> attributes {heir.interface = {func_name = "matvec_roll", roles = ["client.pack"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0.000000e+00> : tensor<1x64xf32>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xf32>)  : i32 {
      %1 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%c0, %1] : tensor<1x64xf32>
      %inserted = tensor.insert %extracted into %arg2[%c0, %1] : tensor<1x64xf32>
      scf.yield %inserted : tensor<1x64xf32>
    }
    return %0 : tensor<1x64xf32>
  }
  func.func @matvec_roll__preprocessing(%cc: !cc, %arg0: tensor<64x64xf32>) -> memref<64x!pt> attributes {heir.interface = {entry_arg_indices = array<i64: 1>, func_name = "matvec_roll", roles = ["server.preprocessing"]}} {
    %c0 = arith.constant 0 : index
    %c1 = arith.constant 1 : index
    %c2 = arith.constant 2 : index
    %c3 = arith.constant 3 : index
    %c4 = arith.constant 4 : index
    %c5 = arith.constant 5 : index
    %c6 = arith.constant 6 : index
    %c7 = arith.constant 7 : index
    %c8 = arith.constant 8 : index
    %c9 = arith.constant 9 : index
    %c10 = arith.constant 10 : index
    %c11 = arith.constant 11 : index
    %c12 = arith.constant 12 : index
    %c13 = arith.constant 13 : index
    %c14 = arith.constant 14 : index
    %c15 = arith.constant 15 : index
    %c16 = arith.constant 16 : index
    %c17 = arith.constant 17 : index
    %c18 = arith.constant 18 : index
    %c19 = arith.constant 19 : index
    %c20 = arith.constant 20 : index
    %c21 = arith.constant 21 : index
    %c22 = arith.constant 22 : index
    %c23 = arith.constant 23 : index
    %c24 = arith.constant 24 : index
    %c25 = arith.constant 25 : index
    %c26 = arith.constant 26 : index
    %c27 = arith.constant 27 : index
    %c28 = arith.constant 28 : index
    %c29 = arith.constant 29 : index
    %c30 = arith.constant 30 : index
    %c31 = arith.constant 31 : index
    %c32 = arith.constant 32 : index
    %c33 = arith.constant 33 : index
    %c34 = arith.constant 34 : index
    %c35 = arith.constant 35 : index
    %c36 = arith.constant 36 : index
    %c37 = arith.constant 37 : index
    %c38 = arith.constant 38 : index
    %c39 = arith.constant 39 : index
    %c40 = arith.constant 40 : index
    %c41 = arith.constant 41 : index
    %c42 = arith.constant 42 : index
    %c43 = arith.constant 43 : index
    %c44 = arith.constant 44 : index
    %c45 = arith.constant 45 : index
    %c46 = arith.constant 46 : index
    %c47 = arith.constant 47 : index
    %c48 = arith.constant 48 : index
    %c49 = arith.constant 49 : index
    %c50 = arith.constant 50 : index
    %c51 = arith.constant 51 : index
    %c52 = arith.constant 52 : index
    %c53 = arith.constant 53 : index
    %c54 = arith.constant 54 : index
    %c55 = arith.constant 55 : index
    %c56 = arith.constant 56 : index
    %c57 = arith.constant 57 : index
    %c58 = arith.constant 58 : index
    %c59 = arith.constant 59 : index
    %c60 = arith.constant 60 : index
    %c61 = arith.constant 61 : index
    %c62 = arith.constant 62 : index
    %c63 = arith.constant 63 : index
    %alloc = memref.alloc() : memref<64x!pt>
    %extracted_slice = tensor.extract_slice %arg0[0, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_0 = tensor.extract_slice %arg0[1, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_1 = tensor.extract_slice %arg0[2, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_2 = tensor.extract_slice %arg0[3, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_3 = tensor.extract_slice %arg0[4, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_4 = tensor.extract_slice %arg0[5, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_5 = tensor.extract_slice %arg0[6, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_6 = tensor.extract_slice %arg0[7, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_7 = tensor.extract_slice %arg0[8, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_8 = tensor.extract_slice %arg0[9, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_9 = tensor.extract_slice %arg0[10, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_10 = tensor.extract_slice %arg0[11, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_11 = tensor.extract_slice %arg0[12, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_12 = tensor.extract_slice %arg0[13, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_13 = tensor.extract_slice %arg0[14, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_14 = tensor.extract_slice %arg0[15, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_15 = tensor.extract_slice %arg0[16, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_16 = tensor.extract_slice %arg0[17, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_17 = tensor.extract_slice %arg0[18, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_18 = tensor.extract_slice %arg0[19, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_19 = tensor.extract_slice %arg0[20, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_20 = tensor.extract_slice %arg0[21, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_21 = tensor.extract_slice %arg0[22, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_22 = tensor.extract_slice %arg0[23, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_23 = tensor.extract_slice %arg0[24, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_24 = tensor.extract_slice %arg0[25, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_25 = tensor.extract_slice %arg0[26, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_26 = tensor.extract_slice %arg0[27, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_27 = tensor.extract_slice %arg0[28, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_28 = tensor.extract_slice %arg0[29, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_29 = tensor.extract_slice %arg0[30, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_30 = tensor.extract_slice %arg0[31, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_31 = tensor.extract_slice %arg0[32, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_32 = tensor.extract_slice %arg0[33, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_33 = tensor.extract_slice %arg0[34, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_34 = tensor.extract_slice %arg0[35, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_35 = tensor.extract_slice %arg0[36, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_36 = tensor.extract_slice %arg0[37, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_37 = tensor.extract_slice %arg0[38, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_38 = tensor.extract_slice %arg0[39, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_39 = tensor.extract_slice %arg0[40, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_40 = tensor.extract_slice %arg0[41, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_41 = tensor.extract_slice %arg0[42, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_42 = tensor.extract_slice %arg0[43, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_43 = tensor.extract_slice %arg0[44, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_44 = tensor.extract_slice %arg0[45, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_45 = tensor.extract_slice %arg0[46, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_46 = tensor.extract_slice %arg0[47, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_47 = tensor.extract_slice %arg0[48, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_48 = tensor.extract_slice %arg0[49, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_49 = tensor.extract_slice %arg0[50, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_50 = tensor.extract_slice %arg0[51, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_51 = tensor.extract_slice %arg0[52, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_52 = tensor.extract_slice %arg0[53, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_53 = tensor.extract_slice %arg0[54, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_54 = tensor.extract_slice %arg0[55, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_55 = tensor.extract_slice %arg0[56, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_56 = tensor.extract_slice %arg0[57, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_57 = tensor.extract_slice %arg0[58, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_58 = tensor.extract_slice %arg0[59, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_59 = tensor.extract_slice %arg0[60, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_60 = tensor.extract_slice %arg0[61, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_61 = tensor.extract_slice %arg0[62, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %extracted_slice_62 = tensor.extract_slice %arg0[63, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
    %0 = call @_assign_layout_3500904802717756403(%extracted_slice) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %1 = call @_assign_layout_3500904802717756403(%extracted_slice_0) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %2 = call @_assign_layout_3500904802717756403(%extracted_slice_1) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %3 = call @_assign_layout_3500904802717756403(%extracted_slice_2) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %4 = call @_assign_layout_3500904802717756403(%extracted_slice_3) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %5 = call @_assign_layout_3500904802717756403(%extracted_slice_4) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %6 = call @_assign_layout_3500904802717756403(%extracted_slice_5) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %7 = call @_assign_layout_3500904802717756403(%extracted_slice_6) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %8 = call @_assign_layout_3500904802717756403(%extracted_slice_7) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %9 = call @_assign_layout_3500904802717756403(%extracted_slice_8) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %10 = call @_assign_layout_3500904802717756403(%extracted_slice_9) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %11 = call @_assign_layout_3500904802717756403(%extracted_slice_10) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %12 = call @_assign_layout_3500904802717756403(%extracted_slice_11) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %13 = call @_assign_layout_3500904802717756403(%extracted_slice_12) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %14 = call @_assign_layout_3500904802717756403(%extracted_slice_13) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %15 = call @_assign_layout_3500904802717756403(%extracted_slice_14) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %16 = call @_assign_layout_3500904802717756403(%extracted_slice_15) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %17 = call @_assign_layout_3500904802717756403(%extracted_slice_16) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %18 = call @_assign_layout_3500904802717756403(%extracted_slice_17) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %19 = call @_assign_layout_3500904802717756403(%extracted_slice_18) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %20 = call @_assign_layout_3500904802717756403(%extracted_slice_19) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %21 = call @_assign_layout_3500904802717756403(%extracted_slice_20) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %22 = call @_assign_layout_3500904802717756403(%extracted_slice_21) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %23 = call @_assign_layout_3500904802717756403(%extracted_slice_22) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %24 = call @_assign_layout_3500904802717756403(%extracted_slice_23) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %25 = call @_assign_layout_3500904802717756403(%extracted_slice_24) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %26 = call @_assign_layout_3500904802717756403(%extracted_slice_25) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %27 = call @_assign_layout_3500904802717756403(%extracted_slice_26) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %28 = call @_assign_layout_3500904802717756403(%extracted_slice_27) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %29 = call @_assign_layout_3500904802717756403(%extracted_slice_28) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %30 = call @_assign_layout_3500904802717756403(%extracted_slice_29) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %31 = call @_assign_layout_3500904802717756403(%extracted_slice_30) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %32 = call @_assign_layout_3500904802717756403(%extracted_slice_31) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %33 = call @_assign_layout_3500904802717756403(%extracted_slice_32) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %34 = call @_assign_layout_3500904802717756403(%extracted_slice_33) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %35 = call @_assign_layout_3500904802717756403(%extracted_slice_34) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %36 = call @_assign_layout_3500904802717756403(%extracted_slice_35) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %37 = call @_assign_layout_3500904802717756403(%extracted_slice_36) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %38 = call @_assign_layout_3500904802717756403(%extracted_slice_37) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %39 = call @_assign_layout_3500904802717756403(%extracted_slice_38) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %40 = call @_assign_layout_3500904802717756403(%extracted_slice_39) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %41 = call @_assign_layout_3500904802717756403(%extracted_slice_40) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %42 = call @_assign_layout_3500904802717756403(%extracted_slice_41) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %43 = call @_assign_layout_3500904802717756403(%extracted_slice_42) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %44 = call @_assign_layout_3500904802717756403(%extracted_slice_43) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %45 = call @_assign_layout_3500904802717756403(%extracted_slice_44) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %46 = call @_assign_layout_3500904802717756403(%extracted_slice_45) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %47 = call @_assign_layout_3500904802717756403(%extracted_slice_46) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %48 = call @_assign_layout_3500904802717756403(%extracted_slice_47) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %49 = call @_assign_layout_3500904802717756403(%extracted_slice_48) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %50 = call @_assign_layout_3500904802717756403(%extracted_slice_49) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %51 = call @_assign_layout_3500904802717756403(%extracted_slice_50) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %52 = call @_assign_layout_3500904802717756403(%extracted_slice_51) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %53 = call @_assign_layout_3500904802717756403(%extracted_slice_52) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %54 = call @_assign_layout_3500904802717756403(%extracted_slice_53) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %55 = call @_assign_layout_3500904802717756403(%extracted_slice_54) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %56 = call @_assign_layout_3500904802717756403(%extracted_slice_55) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %57 = call @_assign_layout_3500904802717756403(%extracted_slice_56) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %58 = call @_assign_layout_3500904802717756403(%extracted_slice_57) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %59 = call @_assign_layout_3500904802717756403(%extracted_slice_58) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %60 = call @_assign_layout_3500904802717756403(%extracted_slice_59) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %61 = call @_assign_layout_3500904802717756403(%extracted_slice_60) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %62 = call @_assign_layout_3500904802717756403(%extracted_slice_61) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %63 = call @_assign_layout_3500904802717756403(%extracted_slice_62) : (tensor<1x64xf32>) -> tensor<1x64xf32>
    %extracted_slice_63 = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %64 = arith.extf %extracted_slice_63 : tensor<64xf32> to tensor<64xf64>
    %pt = openfhe.make_ckks_packed_plaintext %cc, %64 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt, %alloc[%c0] : memref<64x!pt>
    %extracted_slice_64 = tensor.extract_slice %1[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %65 = arith.extf %extracted_slice_64 : tensor<64xf32> to tensor<64xf64>
    %pt_65 = openfhe.make_ckks_packed_plaintext %cc, %65 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_65, %alloc[%c1] : memref<64x!pt>
    %extracted_slice_66 = tensor.extract_slice %2[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %66 = arith.extf %extracted_slice_66 : tensor<64xf32> to tensor<64xf64>
    %pt_67 = openfhe.make_ckks_packed_plaintext %cc, %66 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_67, %alloc[%c2] : memref<64x!pt>
    %extracted_slice_68 = tensor.extract_slice %3[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %67 = arith.extf %extracted_slice_68 : tensor<64xf32> to tensor<64xf64>
    %pt_69 = openfhe.make_ckks_packed_plaintext %cc, %67 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_69, %alloc[%c3] : memref<64x!pt>
    %extracted_slice_70 = tensor.extract_slice %4[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %68 = arith.extf %extracted_slice_70 : tensor<64xf32> to tensor<64xf64>
    %pt_71 = openfhe.make_ckks_packed_plaintext %cc, %68 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_71, %alloc[%c4] : memref<64x!pt>
    %extracted_slice_72 = tensor.extract_slice %5[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %69 = arith.extf %extracted_slice_72 : tensor<64xf32> to tensor<64xf64>
    %pt_73 = openfhe.make_ckks_packed_plaintext %cc, %69 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_73, %alloc[%c5] : memref<64x!pt>
    %extracted_slice_74 = tensor.extract_slice %6[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %70 = arith.extf %extracted_slice_74 : tensor<64xf32> to tensor<64xf64>
    %pt_75 = openfhe.make_ckks_packed_plaintext %cc, %70 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_75, %alloc[%c6] : memref<64x!pt>
    %extracted_slice_76 = tensor.extract_slice %7[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %71 = arith.extf %extracted_slice_76 : tensor<64xf32> to tensor<64xf64>
    %pt_77 = openfhe.make_ckks_packed_plaintext %cc, %71 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_77, %alloc[%c7] : memref<64x!pt>
    %extracted_slice_78 = tensor.extract_slice %8[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %72 = arith.extf %extracted_slice_78 : tensor<64xf32> to tensor<64xf64>
    %pt_79 = openfhe.make_ckks_packed_plaintext %cc, %72 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_79, %alloc[%c8] : memref<64x!pt>
    %extracted_slice_80 = tensor.extract_slice %9[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %73 = arith.extf %extracted_slice_80 : tensor<64xf32> to tensor<64xf64>
    %pt_81 = openfhe.make_ckks_packed_plaintext %cc, %73 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_81, %alloc[%c9] : memref<64x!pt>
    %extracted_slice_82 = tensor.extract_slice %10[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %74 = arith.extf %extracted_slice_82 : tensor<64xf32> to tensor<64xf64>
    %pt_83 = openfhe.make_ckks_packed_plaintext %cc, %74 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_83, %alloc[%c10] : memref<64x!pt>
    %extracted_slice_84 = tensor.extract_slice %11[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %75 = arith.extf %extracted_slice_84 : tensor<64xf32> to tensor<64xf64>
    %pt_85 = openfhe.make_ckks_packed_plaintext %cc, %75 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_85, %alloc[%c11] : memref<64x!pt>
    %extracted_slice_86 = tensor.extract_slice %12[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %76 = arith.extf %extracted_slice_86 : tensor<64xf32> to tensor<64xf64>
    %pt_87 = openfhe.make_ckks_packed_plaintext %cc, %76 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_87, %alloc[%c12] : memref<64x!pt>
    %extracted_slice_88 = tensor.extract_slice %13[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %77 = arith.extf %extracted_slice_88 : tensor<64xf32> to tensor<64xf64>
    %pt_89 = openfhe.make_ckks_packed_plaintext %cc, %77 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_89, %alloc[%c13] : memref<64x!pt>
    %extracted_slice_90 = tensor.extract_slice %14[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %78 = arith.extf %extracted_slice_90 : tensor<64xf32> to tensor<64xf64>
    %pt_91 = openfhe.make_ckks_packed_plaintext %cc, %78 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_91, %alloc[%c14] : memref<64x!pt>
    %extracted_slice_92 = tensor.extract_slice %15[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %79 = arith.extf %extracted_slice_92 : tensor<64xf32> to tensor<64xf64>
    %pt_93 = openfhe.make_ckks_packed_plaintext %cc, %79 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_93, %alloc[%c15] : memref<64x!pt>
    %extracted_slice_94 = tensor.extract_slice %16[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %80 = arith.extf %extracted_slice_94 : tensor<64xf32> to tensor<64xf64>
    %pt_95 = openfhe.make_ckks_packed_plaintext %cc, %80 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_95, %alloc[%c16] : memref<64x!pt>
    %extracted_slice_96 = tensor.extract_slice %17[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %81 = arith.extf %extracted_slice_96 : tensor<64xf32> to tensor<64xf64>
    %pt_97 = openfhe.make_ckks_packed_plaintext %cc, %81 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_97, %alloc[%c17] : memref<64x!pt>
    %extracted_slice_98 = tensor.extract_slice %18[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %82 = arith.extf %extracted_slice_98 : tensor<64xf32> to tensor<64xf64>
    %pt_99 = openfhe.make_ckks_packed_plaintext %cc, %82 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_99, %alloc[%c18] : memref<64x!pt>
    %extracted_slice_100 = tensor.extract_slice %19[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %83 = arith.extf %extracted_slice_100 : tensor<64xf32> to tensor<64xf64>
    %pt_101 = openfhe.make_ckks_packed_plaintext %cc, %83 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_101, %alloc[%c19] : memref<64x!pt>
    %extracted_slice_102 = tensor.extract_slice %20[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %84 = arith.extf %extracted_slice_102 : tensor<64xf32> to tensor<64xf64>
    %pt_103 = openfhe.make_ckks_packed_plaintext %cc, %84 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_103, %alloc[%c20] : memref<64x!pt>
    %extracted_slice_104 = tensor.extract_slice %21[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %85 = arith.extf %extracted_slice_104 : tensor<64xf32> to tensor<64xf64>
    %pt_105 = openfhe.make_ckks_packed_plaintext %cc, %85 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_105, %alloc[%c21] : memref<64x!pt>
    %extracted_slice_106 = tensor.extract_slice %22[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %86 = arith.extf %extracted_slice_106 : tensor<64xf32> to tensor<64xf64>
    %pt_107 = openfhe.make_ckks_packed_plaintext %cc, %86 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_107, %alloc[%c22] : memref<64x!pt>
    %extracted_slice_108 = tensor.extract_slice %23[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %87 = arith.extf %extracted_slice_108 : tensor<64xf32> to tensor<64xf64>
    %pt_109 = openfhe.make_ckks_packed_plaintext %cc, %87 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_109, %alloc[%c23] : memref<64x!pt>
    %extracted_slice_110 = tensor.extract_slice %24[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %88 = arith.extf %extracted_slice_110 : tensor<64xf32> to tensor<64xf64>
    %pt_111 = openfhe.make_ckks_packed_plaintext %cc, %88 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_111, %alloc[%c24] : memref<64x!pt>
    %extracted_slice_112 = tensor.extract_slice %25[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %89 = arith.extf %extracted_slice_112 : tensor<64xf32> to tensor<64xf64>
    %pt_113 = openfhe.make_ckks_packed_plaintext %cc, %89 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_113, %alloc[%c25] : memref<64x!pt>
    %extracted_slice_114 = tensor.extract_slice %26[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %90 = arith.extf %extracted_slice_114 : tensor<64xf32> to tensor<64xf64>
    %pt_115 = openfhe.make_ckks_packed_plaintext %cc, %90 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_115, %alloc[%c26] : memref<64x!pt>
    %extracted_slice_116 = tensor.extract_slice %27[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %91 = arith.extf %extracted_slice_116 : tensor<64xf32> to tensor<64xf64>
    %pt_117 = openfhe.make_ckks_packed_plaintext %cc, %91 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_117, %alloc[%c27] : memref<64x!pt>
    %extracted_slice_118 = tensor.extract_slice %28[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %92 = arith.extf %extracted_slice_118 : tensor<64xf32> to tensor<64xf64>
    %pt_119 = openfhe.make_ckks_packed_plaintext %cc, %92 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_119, %alloc[%c28] : memref<64x!pt>
    %extracted_slice_120 = tensor.extract_slice %29[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %93 = arith.extf %extracted_slice_120 : tensor<64xf32> to tensor<64xf64>
    %pt_121 = openfhe.make_ckks_packed_plaintext %cc, %93 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_121, %alloc[%c29] : memref<64x!pt>
    %extracted_slice_122 = tensor.extract_slice %30[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %94 = arith.extf %extracted_slice_122 : tensor<64xf32> to tensor<64xf64>
    %pt_123 = openfhe.make_ckks_packed_plaintext %cc, %94 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_123, %alloc[%c30] : memref<64x!pt>
    %extracted_slice_124 = tensor.extract_slice %31[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %95 = arith.extf %extracted_slice_124 : tensor<64xf32> to tensor<64xf64>
    %pt_125 = openfhe.make_ckks_packed_plaintext %cc, %95 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_125, %alloc[%c31] : memref<64x!pt>
    %extracted_slice_126 = tensor.extract_slice %32[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %96 = arith.extf %extracted_slice_126 : tensor<64xf32> to tensor<64xf64>
    %pt_127 = openfhe.make_ckks_packed_plaintext %cc, %96 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_127, %alloc[%c32] : memref<64x!pt>
    %extracted_slice_128 = tensor.extract_slice %33[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %97 = arith.extf %extracted_slice_128 : tensor<64xf32> to tensor<64xf64>
    %pt_129 = openfhe.make_ckks_packed_plaintext %cc, %97 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_129, %alloc[%c33] : memref<64x!pt>
    %extracted_slice_130 = tensor.extract_slice %34[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %98 = arith.extf %extracted_slice_130 : tensor<64xf32> to tensor<64xf64>
    %pt_131 = openfhe.make_ckks_packed_plaintext %cc, %98 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_131, %alloc[%c34] : memref<64x!pt>
    %extracted_slice_132 = tensor.extract_slice %35[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %99 = arith.extf %extracted_slice_132 : tensor<64xf32> to tensor<64xf64>
    %pt_133 = openfhe.make_ckks_packed_plaintext %cc, %99 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_133, %alloc[%c35] : memref<64x!pt>
    %extracted_slice_134 = tensor.extract_slice %36[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %100 = arith.extf %extracted_slice_134 : tensor<64xf32> to tensor<64xf64>
    %pt_135 = openfhe.make_ckks_packed_plaintext %cc, %100 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_135, %alloc[%c36] : memref<64x!pt>
    %extracted_slice_136 = tensor.extract_slice %37[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %101 = arith.extf %extracted_slice_136 : tensor<64xf32> to tensor<64xf64>
    %pt_137 = openfhe.make_ckks_packed_plaintext %cc, %101 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_137, %alloc[%c37] : memref<64x!pt>
    %extracted_slice_138 = tensor.extract_slice %38[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %102 = arith.extf %extracted_slice_138 : tensor<64xf32> to tensor<64xf64>
    %pt_139 = openfhe.make_ckks_packed_plaintext %cc, %102 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_139, %alloc[%c38] : memref<64x!pt>
    %extracted_slice_140 = tensor.extract_slice %39[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %103 = arith.extf %extracted_slice_140 : tensor<64xf32> to tensor<64xf64>
    %pt_141 = openfhe.make_ckks_packed_plaintext %cc, %103 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_141, %alloc[%c39] : memref<64x!pt>
    %extracted_slice_142 = tensor.extract_slice %40[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %104 = arith.extf %extracted_slice_142 : tensor<64xf32> to tensor<64xf64>
    %pt_143 = openfhe.make_ckks_packed_plaintext %cc, %104 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_143, %alloc[%c40] : memref<64x!pt>
    %extracted_slice_144 = tensor.extract_slice %41[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %105 = arith.extf %extracted_slice_144 : tensor<64xf32> to tensor<64xf64>
    %pt_145 = openfhe.make_ckks_packed_plaintext %cc, %105 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_145, %alloc[%c41] : memref<64x!pt>
    %extracted_slice_146 = tensor.extract_slice %42[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %106 = arith.extf %extracted_slice_146 : tensor<64xf32> to tensor<64xf64>
    %pt_147 = openfhe.make_ckks_packed_plaintext %cc, %106 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_147, %alloc[%c42] : memref<64x!pt>
    %extracted_slice_148 = tensor.extract_slice %43[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %107 = arith.extf %extracted_slice_148 : tensor<64xf32> to tensor<64xf64>
    %pt_149 = openfhe.make_ckks_packed_plaintext %cc, %107 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_149, %alloc[%c43] : memref<64x!pt>
    %extracted_slice_150 = tensor.extract_slice %44[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %108 = arith.extf %extracted_slice_150 : tensor<64xf32> to tensor<64xf64>
    %pt_151 = openfhe.make_ckks_packed_plaintext %cc, %108 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_151, %alloc[%c44] : memref<64x!pt>
    %extracted_slice_152 = tensor.extract_slice %45[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %109 = arith.extf %extracted_slice_152 : tensor<64xf32> to tensor<64xf64>
    %pt_153 = openfhe.make_ckks_packed_plaintext %cc, %109 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_153, %alloc[%c45] : memref<64x!pt>
    %extracted_slice_154 = tensor.extract_slice %46[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %110 = arith.extf %extracted_slice_154 : tensor<64xf32> to tensor<64xf64>
    %pt_155 = openfhe.make_ckks_packed_plaintext %cc, %110 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_155, %alloc[%c46] : memref<64x!pt>
    %extracted_slice_156 = tensor.extract_slice %47[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %111 = arith.extf %extracted_slice_156 : tensor<64xf32> to tensor<64xf64>
    %pt_157 = openfhe.make_ckks_packed_plaintext %cc, %111 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_157, %alloc[%c47] : memref<64x!pt>
    %extracted_slice_158 = tensor.extract_slice %48[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %112 = arith.extf %extracted_slice_158 : tensor<64xf32> to tensor<64xf64>
    %pt_159 = openfhe.make_ckks_packed_plaintext %cc, %112 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_159, %alloc[%c48] : memref<64x!pt>
    %extracted_slice_160 = tensor.extract_slice %49[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %113 = arith.extf %extracted_slice_160 : tensor<64xf32> to tensor<64xf64>
    %pt_161 = openfhe.make_ckks_packed_plaintext %cc, %113 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_161, %alloc[%c49] : memref<64x!pt>
    %extracted_slice_162 = tensor.extract_slice %50[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %114 = arith.extf %extracted_slice_162 : tensor<64xf32> to tensor<64xf64>
    %pt_163 = openfhe.make_ckks_packed_plaintext %cc, %114 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_163, %alloc[%c50] : memref<64x!pt>
    %extracted_slice_164 = tensor.extract_slice %51[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %115 = arith.extf %extracted_slice_164 : tensor<64xf32> to tensor<64xf64>
    %pt_165 = openfhe.make_ckks_packed_plaintext %cc, %115 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_165, %alloc[%c51] : memref<64x!pt>
    %extracted_slice_166 = tensor.extract_slice %52[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %116 = arith.extf %extracted_slice_166 : tensor<64xf32> to tensor<64xf64>
    %pt_167 = openfhe.make_ckks_packed_plaintext %cc, %116 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_167, %alloc[%c52] : memref<64x!pt>
    %extracted_slice_168 = tensor.extract_slice %53[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %117 = arith.extf %extracted_slice_168 : tensor<64xf32> to tensor<64xf64>
    %pt_169 = openfhe.make_ckks_packed_plaintext %cc, %117 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_169, %alloc[%c53] : memref<64x!pt>
    %extracted_slice_170 = tensor.extract_slice %54[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %118 = arith.extf %extracted_slice_170 : tensor<64xf32> to tensor<64xf64>
    %pt_171 = openfhe.make_ckks_packed_plaintext %cc, %118 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_171, %alloc[%c54] : memref<64x!pt>
    %extracted_slice_172 = tensor.extract_slice %55[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %119 = arith.extf %extracted_slice_172 : tensor<64xf32> to tensor<64xf64>
    %pt_173 = openfhe.make_ckks_packed_plaintext %cc, %119 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_173, %alloc[%c55] : memref<64x!pt>
    %extracted_slice_174 = tensor.extract_slice %56[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %120 = arith.extf %extracted_slice_174 : tensor<64xf32> to tensor<64xf64>
    %pt_175 = openfhe.make_ckks_packed_plaintext %cc, %120 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_175, %alloc[%c56] : memref<64x!pt>
    %extracted_slice_176 = tensor.extract_slice %57[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %121 = arith.extf %extracted_slice_176 : tensor<64xf32> to tensor<64xf64>
    %pt_177 = openfhe.make_ckks_packed_plaintext %cc, %121 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_177, %alloc[%c57] : memref<64x!pt>
    %extracted_slice_178 = tensor.extract_slice %58[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %122 = arith.extf %extracted_slice_178 : tensor<64xf32> to tensor<64xf64>
    %pt_179 = openfhe.make_ckks_packed_plaintext %cc, %122 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_179, %alloc[%c58] : memref<64x!pt>
    %extracted_slice_180 = tensor.extract_slice %59[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %123 = arith.extf %extracted_slice_180 : tensor<64xf32> to tensor<64xf64>
    %pt_181 = openfhe.make_ckks_packed_plaintext %cc, %123 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_181, %alloc[%c59] : memref<64x!pt>
    %extracted_slice_182 = tensor.extract_slice %60[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %124 = arith.extf %extracted_slice_182 : tensor<64xf32> to tensor<64xf64>
    %pt_183 = openfhe.make_ckks_packed_plaintext %cc, %124 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_183, %alloc[%c60] : memref<64x!pt>
    %extracted_slice_184 = tensor.extract_slice %61[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %125 = arith.extf %extracted_slice_184 : tensor<64xf32> to tensor<64xf64>
    %pt_185 = openfhe.make_ckks_packed_plaintext %cc, %125 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_185, %alloc[%c61] : memref<64x!pt>
    %extracted_slice_186 = tensor.extract_slice %62[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %126 = arith.extf %extracted_slice_186 : tensor<64xf32> to tensor<64xf64>
    %pt_187 = openfhe.make_ckks_packed_plaintext %cc, %126 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_187, %alloc[%c62] : memref<64x!pt>
    %extracted_slice_188 = tensor.extract_slice %63[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %127 = arith.extf %extracted_slice_188 : tensor<64xf32> to tensor<64xf64>
    %pt_189 = openfhe.make_ckks_packed_plaintext %cc, %127 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_189, %alloc[%c63] : memref<64x!pt>
    return %alloc : memref<64x!pt>
  }
  func.func @matvec_roll__preprocessed(%cc: !cc, %arg0: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1, 64>}, tensor_ext.original_type = #original_type}, %arg1: tensor<64x64xf32>, %arg2: memref<64x!pt>) -> tensor<1x!ct> attributes {heir.interface = {func_name = "matvec_roll", roles = ["client.preprocessed", "server.evaluate"]}} {
    %cst = arith.constant dense<[5, 4, 7, 6, 3, 1, 2]> : tensor<7xindex>
    %c0 = arith.constant 0 : index
    %c1 = arith.constant 1 : index
    %c2 = arith.constant 2 : index
    %c3 = arith.constant 3 : index
    %c4 = arith.constant 4 : index
    %c5 = arith.constant 5 : index
    %c6 = arith.constant 6 : index
    %c7 = arith.constant 7 : index
    %c8 = arith.constant 8 : index
    %c16 = arith.constant 16 : index
    %c24 = arith.constant 24 : index
    %c32 = arith.constant 32 : index
    %c40 = arith.constant 40 : index
    %c48 = arith.constant 48 : index
    %c56 = arith.constant 56 : index
    %c9 = arith.constant 9 : index
    %c10 = arith.constant 10 : index
    %c11 = arith.constant 11 : index
    %c12 = arith.constant 12 : index
    %c13 = arith.constant 13 : index
    %c14 = arith.constant 14 : index
    %c15 = arith.constant 15 : index
    %c17 = arith.constant 17 : index
    %c18 = arith.constant 18 : index
    %c19 = arith.constant 19 : index
    %c20 = arith.constant 20 : index
    %c21 = arith.constant 21 : index
    %c22 = arith.constant 22 : index
    %c23 = arith.constant 23 : index
    %c25 = arith.constant 25 : index
    %c26 = arith.constant 26 : index
    %c27 = arith.constant 27 : index
    %c28 = arith.constant 28 : index
    %c29 = arith.constant 29 : index
    %c30 = arith.constant 30 : index
    %c31 = arith.constant 31 : index
    %c33 = arith.constant 33 : index
    %c34 = arith.constant 34 : index
    %c35 = arith.constant 35 : index
    %c36 = arith.constant 36 : index
    %c37 = arith.constant 37 : index
    %c38 = arith.constant 38 : index
    %c39 = arith.constant 39 : index
    %c41 = arith.constant 41 : index
    %c42 = arith.constant 42 : index
    %c43 = arith.constant 43 : index
    %c44 = arith.constant 44 : index
    %c45 = arith.constant 45 : index
    %c46 = arith.constant 46 : index
    %c47 = arith.constant 47 : index
    %c49 = arith.constant 49 : index
    %c50 = arith.constant 50 : index
    %c51 = arith.constant 51 : index
    %c52 = arith.constant 52 : index
    %c53 = arith.constant 53 : index
    %c54 = arith.constant 54 : index
    %c55 = arith.constant 55 : index
    %c57 = arith.constant 57 : index
    %c58 = arith.constant 58 : index
    %c59 = arith.constant 59 : index
    %c60 = arith.constant 60 : index
    %c61 = arith.constant 61 : index
    %c62 = arith.constant 62 : index
    %c63 = arith.constant 63 : index
    %pt = memref.load %arg2[%c0] : memref<64x!pt>
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %digit_decomp = openfhe.fast_rotation_precompute %cc, %extracted : (!cc, !ct) -> !digit_decomp
    %ct = openfhe.mul_plain %cc, %extracted, %pt : (!cc, !ct, !pt) -> !ct
    %pt_0 = memref.load %arg2[%c1] : memref<64x!pt>
    %0 = tensor.empty() : tensor<7x!ct>
    %pt_1 = memref.load %arg2[%c2] : memref<64x!pt>
    %pt_2 = memref.load %arg2[%c3] : memref<64x!pt>
    %pt_3 = memref.load %arg2[%c4] : memref<64x!pt>
    %pt_4 = memref.load %arg2[%c5] : memref<64x!pt>
    %pt_5 = memref.load %arg2[%c6] : memref<64x!pt>
    %pt_6 = memref.load %arg2[%c7] : memref<64x!pt>
    %pt_7 = memref.load %arg2[%c8] : memref<64x!pt>
    %ct_8 = openfhe.mul_plain %cc, %extracted, %pt_7 : (!cc, !ct, !pt) -> !ct
    %pt_9 = memref.load %arg2[%c9] : memref<64x!pt>
    %pt_10 = memref.load %arg2[%c10] : memref<64x!pt>
    %pt_11 = memref.load %arg2[%c11] : memref<64x!pt>
    %pt_12 = memref.load %arg2[%c12] : memref<64x!pt>
    %pt_13 = memref.load %arg2[%c13] : memref<64x!pt>
    %pt_14 = memref.load %arg2[%c14] : memref<64x!pt>
    %pt_15 = memref.load %arg2[%c15] : memref<64x!pt>
    %pt_16 = memref.load %arg2[%c16] : memref<64x!pt>
    %ct_17 = openfhe.mul_plain %cc, %extracted, %pt_16 : (!cc, !ct, !pt) -> !ct
    %pt_18 = memref.load %arg2[%c17] : memref<64x!pt>
    %pt_19 = memref.load %arg2[%c18] : memref<64x!pt>
    %pt_20 = memref.load %arg2[%c19] : memref<64x!pt>
    %pt_21 = memref.load %arg2[%c20] : memref<64x!pt>
    %pt_22 = memref.load %arg2[%c21] : memref<64x!pt>
    %pt_23 = memref.load %arg2[%c22] : memref<64x!pt>
    %pt_24 = memref.load %arg2[%c23] : memref<64x!pt>
    %pt_25 = memref.load %arg2[%c24] : memref<64x!pt>
    %ct_26 = openfhe.mul_plain %cc, %extracted, %pt_25 : (!cc, !ct, !pt) -> !ct
    %pt_27 = memref.load %arg2[%c25] : memref<64x!pt>
    %pt_28 = memref.load %arg2[%c26] : memref<64x!pt>
    %pt_29 = memref.load %arg2[%c27] : memref<64x!pt>
    %pt_30 = memref.load %arg2[%c28] : memref<64x!pt>
    %pt_31 = memref.load %arg2[%c29] : memref<64x!pt>
    %pt_32 = memref.load %arg2[%c30] : memref<64x!pt>
    %pt_33 = memref.load %arg2[%c31] : memref<64x!pt>
    %pt_34 = memref.load %arg2[%c32] : memref<64x!pt>
    %ct_35 = openfhe.mul_plain %cc, %extracted, %pt_34 : (!cc, !ct, !pt) -> !ct
    %pt_36 = memref.load %arg2[%c33] : memref<64x!pt>
    %pt_37 = memref.load %arg2[%c34] : memref<64x!pt>
    %pt_38 = memref.load %arg2[%c35] : memref<64x!pt>
    %pt_39 = memref.load %arg2[%c36] : memref<64x!pt>
    %pt_40 = memref.load %arg2[%c37] : memref<64x!pt>
    %pt_41 = memref.load %arg2[%c38] : memref<64x!pt>
    %pt_42 = memref.load %arg2[%c39] : memref<64x!pt>
    %pt_43 = memref.load %arg2[%c40] : memref<64x!pt>
    %ct_44 = openfhe.mul_plain %cc, %extracted, %pt_43 : (!cc, !ct, !pt) -> !ct
    %pt_45 = memref.load %arg2[%c41] : memref<64x!pt>
    %pt_46 = memref.load %arg2[%c42] : memref<64x!pt>
    %pt_47 = memref.load %arg2[%c43] : memref<64x!pt>
    %pt_48 = memref.load %arg2[%c44] : memref<64x!pt>
    %pt_49 = memref.load %arg2[%c45] : memref<64x!pt>
    %pt_50 = memref.load %arg2[%c46] : memref<64x!pt>
    %pt_51 = memref.load %arg2[%c47] : memref<64x!pt>
    %pt_52 = memref.load %arg2[%c48] : memref<64x!pt>
    %ct_53 = openfhe.mul_plain %cc, %extracted, %pt_52 : (!cc, !ct, !pt) -> !ct
    %pt_54 = memref.load %arg2[%c49] : memref<64x!pt>
    %pt_55 = memref.load %arg2[%c50] : memref<64x!pt>
    %pt_56 = memref.load %arg2[%c51] : memref<64x!pt>
    %pt_57 = memref.load %arg2[%c52] : memref<64x!pt>
    %pt_58 = memref.load %arg2[%c53] : memref<64x!pt>
    %pt_59 = memref.load %arg2[%c54] : memref<64x!pt>
    %pt_60 = memref.load %arg2[%c55] : memref<64x!pt>
    %pt_61 = memref.load %arg2[%c56] : memref<64x!pt>
    %ct_62 = openfhe.mul_plain %cc, %extracted, %pt_61 : (!cc, !ct, !pt) -> !ct
    %pt_63 = memref.load %arg2[%c57] : memref<64x!pt>
    %pt_64 = memref.load %arg2[%c58] : memref<64x!pt>
    %pt_65 = memref.load %arg2[%c59] : memref<64x!pt>
    %pt_66 = memref.load %arg2[%c60] : memref<64x!pt>
    %pt_67 = memref.load %arg2[%c61] : memref<64x!pt>
    %pt_68 = memref.load %arg2[%c62] : memref<64x!pt>
    %pt_69 = memref.load %arg2[%c63] : memref<64x!pt>
    %1 = tensor.empty() : tensor<1x!ct>
    %2 = scf.forall (%arg3) in (7) shared_outs(%arg4 = %0) -> (tensor<7x!ct>) {
      %extracted_204 = tensor.extract %cst[%arg3] : tensor<7xindex>
      %ct_205 = openfhe.fast_rotation %cc, %extracted, %extracted_204, %digit_decomp <cyclotomicOrder = 0> : (!cc, !ct, index, !digit_decomp) -> !ct
      %from_elements = tensor.from_elements %ct_205 : tensor<1x!ct>
      scf.forall.in_parallel {
        tensor.parallel_insert_slice %from_elements into %arg4[%arg3] [1] [1] : tensor<1x!ct> into tensor<7x!ct>
      }
    }
    %extracted_70 = tensor.extract %2[%c0] : tensor<7x!ct>
    %extracted_71 = tensor.extract %2[%c1] : tensor<7x!ct>
    %extracted_72 = tensor.extract %2[%c2] : tensor<7x!ct>
    %extracted_73 = tensor.extract %2[%c3] : tensor<7x!ct>
    %extracted_74 = tensor.extract %2[%c4] : tensor<7x!ct>
    %extracted_75 = tensor.extract %2[%c5] : tensor<7x!ct>
    %extracted_76 = tensor.extract %2[%c6] : tensor<7x!ct>
    %ct_77 = openfhe.mul_plain %cc, %extracted_76, %pt_1 : (!cc, !ct, !pt) -> !ct
    %ct_78 = openfhe.mul_plain %cc, %extracted_74, %pt_2 : (!cc, !ct, !pt) -> !ct
    %ct_79 = openfhe.mul_plain %cc, %extracted_71, %pt_3 : (!cc, !ct, !pt) -> !ct
    %ct_80 = openfhe.mul_plain %cc, %extracted_70, %pt_4 : (!cc, !ct, !pt) -> !ct
    %ct_81 = openfhe.mul_plain %cc, %extracted_73, %pt_5 : (!cc, !ct, !pt) -> !ct
    %ct_82 = openfhe.mul_plain %cc, %extracted_72, %pt_6 : (!cc, !ct, !pt) -> !ct
    %ct_83 = openfhe.mul_plain %cc, %extracted_75, %pt_9 : (!cc, !ct, !pt) -> !ct
    %ct_84 = openfhe.mul_plain %cc, %extracted_76, %pt_10 : (!cc, !ct, !pt) -> !ct
    %ct_85 = openfhe.mul_plain %cc, %extracted_74, %pt_11 : (!cc, !ct, !pt) -> !ct
    %ct_86 = openfhe.mul_plain %cc, %extracted_71, %pt_12 : (!cc, !ct, !pt) -> !ct
    %ct_87 = openfhe.mul_plain %cc, %extracted_70, %pt_13 : (!cc, !ct, !pt) -> !ct
    %ct_88 = openfhe.mul_plain %cc, %extracted_73, %pt_14 : (!cc, !ct, !pt) -> !ct
    %ct_89 = openfhe.mul_plain %cc, %extracted_72, %pt_15 : (!cc, !ct, !pt) -> !ct
    %ct_90 = openfhe.add_inplace %cc, %ct_8, %ct_83 : (!cc, !ct, !ct) -> !ct
    %ct_91 = openfhe.add_inplace %cc, %ct_84, %ct_85 : (!cc, !ct, !ct) -> !ct
    %ct_92 = openfhe.add_inplace %cc, %ct_90, %ct_91 : (!cc, !ct, !ct) -> !ct
    %ct_93 = openfhe.add_inplace %cc, %ct_86, %ct_87 : (!cc, !ct, !ct) -> !ct
    %ct_94 = openfhe.add_inplace %cc, %ct_88, %ct_89 : (!cc, !ct, !ct) -> !ct
    %ct_95 = openfhe.add_inplace %cc, %ct_93, %ct_94 : (!cc, !ct, !ct) -> !ct
    %ct_96 = openfhe.add_inplace %cc, %ct_92, %ct_95 : (!cc, !ct, !ct) -> !ct
    %ct_97 = openfhe.rot %cc, %ct_96, %c8 : (!cc, !ct, index) -> !ct
    %ct_98 = openfhe.mul_plain %cc, %extracted_75, %pt_18 : (!cc, !ct, !pt) -> !ct
    %ct_99 = openfhe.mul_plain %cc, %extracted_76, %pt_19 : (!cc, !ct, !pt) -> !ct
    %ct_100 = openfhe.mul_plain %cc, %extracted_74, %pt_20 : (!cc, !ct, !pt) -> !ct
    %ct_101 = openfhe.mul_plain %cc, %extracted_71, %pt_21 : (!cc, !ct, !pt) -> !ct
    %ct_102 = openfhe.mul_plain %cc, %extracted_70, %pt_22 : (!cc, !ct, !pt) -> !ct
    %ct_103 = openfhe.mul_plain %cc, %extracted_73, %pt_23 : (!cc, !ct, !pt) -> !ct
    %ct_104 = openfhe.mul_plain %cc, %extracted_72, %pt_24 : (!cc, !ct, !pt) -> !ct
    %ct_105 = openfhe.add_inplace %cc, %ct_17, %ct_98 : (!cc, !ct, !ct) -> !ct
    %ct_106 = openfhe.add_inplace %cc, %ct_99, %ct_100 : (!cc, !ct, !ct) -> !ct
    %ct_107 = openfhe.add_inplace %cc, %ct_105, %ct_106 : (!cc, !ct, !ct) -> !ct
    %ct_108 = openfhe.add_inplace %cc, %ct_101, %ct_102 : (!cc, !ct, !ct) -> !ct
    %ct_109 = openfhe.add_inplace %cc, %ct_103, %ct_104 : (!cc, !ct, !ct) -> !ct
    %ct_110 = openfhe.add_inplace %cc, %ct_108, %ct_109 : (!cc, !ct, !ct) -> !ct
    %ct_111 = openfhe.add_inplace %cc, %ct_107, %ct_110 : (!cc, !ct, !ct) -> !ct
    %ct_112 = openfhe.rot %cc, %ct_111, %c16 : (!cc, !ct, index) -> !ct
    %ct_113 = openfhe.mul_plain %cc, %extracted_75, %pt_27 : (!cc, !ct, !pt) -> !ct
    %ct_114 = openfhe.mul_plain %cc, %extracted_76, %pt_28 : (!cc, !ct, !pt) -> !ct
    %ct_115 = openfhe.mul_plain %cc, %extracted_74, %pt_29 : (!cc, !ct, !pt) -> !ct
    %ct_116 = openfhe.mul_plain %cc, %extracted_71, %pt_30 : (!cc, !ct, !pt) -> !ct
    %ct_117 = openfhe.mul_plain %cc, %extracted_70, %pt_31 : (!cc, !ct, !pt) -> !ct
    %ct_118 = openfhe.mul_plain %cc, %extracted_73, %pt_32 : (!cc, !ct, !pt) -> !ct
    %ct_119 = openfhe.mul_plain %cc, %extracted_72, %pt_33 : (!cc, !ct, !pt) -> !ct
    %ct_120 = openfhe.add_inplace %cc, %ct_26, %ct_113 : (!cc, !ct, !ct) -> !ct
    %ct_121 = openfhe.add_inplace %cc, %ct_114, %ct_115 : (!cc, !ct, !ct) -> !ct
    %ct_122 = openfhe.add_inplace %cc, %ct_120, %ct_121 : (!cc, !ct, !ct) -> !ct
    %ct_123 = openfhe.add_inplace %cc, %ct_116, %ct_117 : (!cc, !ct, !ct) -> !ct
    %ct_124 = openfhe.add_inplace %cc, %ct_118, %ct_119 : (!cc, !ct, !ct) -> !ct
    %ct_125 = openfhe.add_inplace %cc, %ct_123, %ct_124 : (!cc, !ct, !ct) -> !ct
    %ct_126 = openfhe.add_inplace %cc, %ct_122, %ct_125 : (!cc, !ct, !ct) -> !ct
    %ct_127 = openfhe.rot %cc, %ct_126, %c24 : (!cc, !ct, index) -> !ct
    %ct_128 = openfhe.mul_plain %cc, %extracted_75, %pt_36 : (!cc, !ct, !pt) -> !ct
    %ct_129 = openfhe.mul_plain %cc, %extracted_76, %pt_37 : (!cc, !ct, !pt) -> !ct
    %ct_130 = openfhe.mul_plain %cc, %extracted_74, %pt_38 : (!cc, !ct, !pt) -> !ct
    %ct_131 = openfhe.mul_plain %cc, %extracted_71, %pt_39 : (!cc, !ct, !pt) -> !ct
    %ct_132 = openfhe.mul_plain %cc, %extracted_70, %pt_40 : (!cc, !ct, !pt) -> !ct
    %ct_133 = openfhe.mul_plain %cc, %extracted_73, %pt_41 : (!cc, !ct, !pt) -> !ct
    %ct_134 = openfhe.mul_plain %cc, %extracted_72, %pt_42 : (!cc, !ct, !pt) -> !ct
    %ct_135 = openfhe.add_inplace %cc, %ct_35, %ct_128 : (!cc, !ct, !ct) -> !ct
    %ct_136 = openfhe.add_inplace %cc, %ct_129, %ct_130 : (!cc, !ct, !ct) -> !ct
    %ct_137 = openfhe.add_inplace %cc, %ct_135, %ct_136 : (!cc, !ct, !ct) -> !ct
    %ct_138 = openfhe.add_inplace %cc, %ct_131, %ct_132 : (!cc, !ct, !ct) -> !ct
    %ct_139 = openfhe.add_inplace %cc, %ct_133, %ct_134 : (!cc, !ct, !ct) -> !ct
    %ct_140 = openfhe.add_inplace %cc, %ct_138, %ct_139 : (!cc, !ct, !ct) -> !ct
    %ct_141 = openfhe.add_inplace %cc, %ct_137, %ct_140 : (!cc, !ct, !ct) -> !ct
    %ct_142 = openfhe.rot %cc, %ct_141, %c32 : (!cc, !ct, index) -> !ct
    %ct_143 = openfhe.mul_plain %cc, %extracted_75, %pt_45 : (!cc, !ct, !pt) -> !ct
    %ct_144 = openfhe.mul_plain %cc, %extracted_76, %pt_46 : (!cc, !ct, !pt) -> !ct
    %ct_145 = openfhe.mul_plain %cc, %extracted_74, %pt_47 : (!cc, !ct, !pt) -> !ct
    %ct_146 = openfhe.mul_plain %cc, %extracted_71, %pt_48 : (!cc, !ct, !pt) -> !ct
    %ct_147 = openfhe.mul_plain %cc, %extracted_70, %pt_49 : (!cc, !ct, !pt) -> !ct
    %ct_148 = openfhe.mul_plain %cc, %extracted_73, %pt_50 : (!cc, !ct, !pt) -> !ct
    %ct_149 = openfhe.mul_plain %cc, %extracted_72, %pt_51 : (!cc, !ct, !pt) -> !ct
    %ct_150 = openfhe.add_inplace %cc, %ct_44, %ct_143 : (!cc, !ct, !ct) -> !ct
    %ct_151 = openfhe.add_inplace %cc, %ct_144, %ct_145 : (!cc, !ct, !ct) -> !ct
    %ct_152 = openfhe.add_inplace %cc, %ct_150, %ct_151 : (!cc, !ct, !ct) -> !ct
    %ct_153 = openfhe.add_inplace %cc, %ct_146, %ct_147 : (!cc, !ct, !ct) -> !ct
    %ct_154 = openfhe.add_inplace %cc, %ct_148, %ct_149 : (!cc, !ct, !ct) -> !ct
    %ct_155 = openfhe.add_inplace %cc, %ct_153, %ct_154 : (!cc, !ct, !ct) -> !ct
    %ct_156 = openfhe.add_inplace %cc, %ct_152, %ct_155 : (!cc, !ct, !ct) -> !ct
    %ct_157 = openfhe.rot %cc, %ct_156, %c40 : (!cc, !ct, index) -> !ct
    %ct_158 = openfhe.mul_plain %cc, %extracted_75, %pt_54 : (!cc, !ct, !pt) -> !ct
    %ct_159 = openfhe.mul_plain %cc, %extracted_76, %pt_55 : (!cc, !ct, !pt) -> !ct
    %ct_160 = openfhe.mul_plain %cc, %extracted_74, %pt_56 : (!cc, !ct, !pt) -> !ct
    %ct_161 = openfhe.mul_plain %cc, %extracted_71, %pt_57 : (!cc, !ct, !pt) -> !ct
    %ct_162 = openfhe.mul_plain %cc, %extracted_70, %pt_58 : (!cc, !ct, !pt) -> !ct
    %ct_163 = openfhe.mul_plain %cc, %extracted_73, %pt_59 : (!cc, !ct, !pt) -> !ct
    %ct_164 = openfhe.mul_plain %cc, %extracted_72, %pt_60 : (!cc, !ct, !pt) -> !ct
    %ct_165 = openfhe.add_inplace %cc, %ct_53, %ct_158 : (!cc, !ct, !ct) -> !ct
    %ct_166 = openfhe.add_inplace %cc, %ct_159, %ct_160 : (!cc, !ct, !ct) -> !ct
    %ct_167 = openfhe.add_inplace %cc, %ct_165, %ct_166 : (!cc, !ct, !ct) -> !ct
    %ct_168 = openfhe.add_inplace %cc, %ct_161, %ct_162 : (!cc, !ct, !ct) -> !ct
    %ct_169 = openfhe.add_inplace %cc, %ct_163, %ct_164 : (!cc, !ct, !ct) -> !ct
    %ct_170 = openfhe.add_inplace %cc, %ct_168, %ct_169 : (!cc, !ct, !ct) -> !ct
    %ct_171 = openfhe.add_inplace %cc, %ct_167, %ct_170 : (!cc, !ct, !ct) -> !ct
    %ct_172 = openfhe.rot %cc, %ct_171, %c48 : (!cc, !ct, index) -> !ct
    %ct_173 = openfhe.mul_plain %cc, %extracted_75, %pt_63 : (!cc, !ct, !pt) -> !ct
    %ct_174 = openfhe.mul_plain %cc, %extracted_76, %pt_64 : (!cc, !ct, !pt) -> !ct
    %ct_175 = openfhe.mul_plain %cc, %extracted_74, %pt_65 : (!cc, !ct, !pt) -> !ct
    %ct_176 = openfhe.mul_plain %cc, %extracted_71, %pt_66 : (!cc, !ct, !pt) -> !ct
    %ct_177 = openfhe.mul_plain %cc, %extracted_70, %pt_67 : (!cc, !ct, !pt) -> !ct
    %ct_178 = openfhe.mul_plain %cc, %extracted_73, %pt_68 : (!cc, !ct, !pt) -> !ct
    %ct_179 = openfhe.mul_plain %cc, %extracted_72, %pt_69 : (!cc, !ct, !pt) -> !ct
    %ct_180 = openfhe.add_inplace %cc, %ct_62, %ct_173 : (!cc, !ct, !ct) -> !ct
    %ct_181 = openfhe.add_inplace %cc, %ct_174, %ct_175 : (!cc, !ct, !ct) -> !ct
    %ct_182 = openfhe.add_inplace %cc, %ct_180, %ct_181 : (!cc, !ct, !ct) -> !ct
    %ct_183 = openfhe.add_inplace %cc, %ct_176, %ct_177 : (!cc, !ct, !ct) -> !ct
    %ct_184 = openfhe.add_inplace %cc, %ct_178, %ct_179 : (!cc, !ct, !ct) -> !ct
    %ct_185 = openfhe.add_inplace %cc, %ct_183, %ct_184 : (!cc, !ct, !ct) -> !ct
    %ct_186 = openfhe.add_inplace %cc, %ct_182, %ct_185 : (!cc, !ct, !ct) -> !ct
    %ct_187 = openfhe.rot %cc, %ct_186, %c56 : (!cc, !ct, index) -> !ct
    %ct_188 = openfhe.add_inplace %cc, %ct_78, %ct_79 : (!cc, !ct, !ct) -> !ct
    %ct_189 = openfhe.add_inplace %cc, %ct_80, %ct_81 : (!cc, !ct, !ct) -> !ct
    %ct_190 = openfhe.add_inplace %cc, %ct_188, %ct_189 : (!cc, !ct, !ct) -> !ct
    %ct_191 = openfhe.add_inplace %cc, %ct_82, %ct_97 : (!cc, !ct, !ct) -> !ct
    %ct_192 = openfhe.add_inplace %cc, %ct_112, %ct_127 : (!cc, !ct, !ct) -> !ct
    %ct_193 = openfhe.add_inplace %cc, %ct_191, %ct_192 : (!cc, !ct, !ct) -> !ct
    %ct_194 = openfhe.add_inplace %cc, %ct_142, %ct_157 : (!cc, !ct, !ct) -> !ct
    %ct_195 = openfhe.add_inplace %cc, %ct_172, %ct_187 : (!cc, !ct, !ct) -> !ct
    %ct_196 = openfhe.add_inplace %cc, %ct_194, %ct_195 : (!cc, !ct, !ct) -> !ct
    %ct_197 = openfhe.add_inplace %cc, %ct_193, %ct_196 : (!cc, !ct, !ct) -> !ct
    %ct_198 = openfhe.mul_plain %cc, %extracted_75, %pt_0 : (!cc, !ct, !pt) -> !ct
    %ct_199 = openfhe.add_inplace %cc, %ct, %ct_198 : (!cc, !ct, !ct) -> !ct
    %ct_200 = openfhe.add_inplace %cc, %ct_199, %ct_77 : (!cc, !ct, !ct) -> !ct
    %ct_201 = openfhe.add_inplace %cc, %ct_200, %ct_190 : (!cc, !ct, !ct) -> !ct
    %ct_202 = openfhe.add_inplace %cc, %ct_201, %ct_197 : (!cc, !ct, !ct) -> !ct
    %ct_203 = openfhe.mod_reduce_inplace %cc, %ct_202 : (!cc, !ct) -> !ct
    %inserted = tensor.insert %ct_203 into %1[%c0] : tensor<1x!ct>
    return %inserted : tensor<1x!ct>
  }
  func.func @matvec_roll(%cc: !cc, %arg0: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 1, 64>}, tensor_ext.original_type = #original_type}, %arg1: tensor<64x64xf32>) -> (tensor<1x!ct> {tensor_ext.original_type = #original_type}) attributes {heir.interface = {func_name = "matvec_roll", input_types = [tensor<1x64xf32>, tensor<64x64xf32>], result_types = [tensor<1x64xf32>], roles = ["entry"]}} {
    %0 = call @matvec_roll__preprocessing(%cc, %arg1) : (!cc, tensor<64x64xf32>) -> memref<64x!pt>
    %1 = call @matvec_roll__preprocessed(%cc, %arg0, %arg1, %0) : (!cc, tensor<1x!ct>, tensor<64x64xf32>, memref<64x!pt>) -> tensor<1x!ct>
    return %1 : tensor<1x!ct>
  }
  func.func @matvec_roll__encrypt__arg0(%cc: !cc, %arg0: tensor<1x64xf32>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "matvec_roll", index = 0 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0.000000e+00> : tensor<1x64xf32>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xf32>)  : i32 {
      %2 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%c0, %2] : tensor<1x64xf32>
      %inserted = tensor.insert %extracted into %arg2[%c0, %2] : tensor<1x64xf32>
      scf.yield %inserted : tensor<1x64xf32>
    }
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
    %1 = arith.extf %extracted_slice : tensor<64xf32> to tensor<64xf64>
    %pt = openfhe.make_ckks_packed_plaintext %cc, %1 : (!cc, tensor<64xf64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    %from_elements = tensor.from_elements %ct : tensor<1x!ct>
    return %from_elements : tensor<1x!ct>
  }
  func.func @matvec_roll__decrypt__result0(%cc: !cc, %arg0: tensor<1x!ct>, %sk: !sk) -> tensor<1x64xf32> attributes {heir.interface = {func_name = "matvec_roll", index = 0 : i64, roles = ["client.decrypt"]}} {
    %cst = arith.constant dense<0.000000e+00> : tensor<1x64xf32>
    %c0_i32 = arith.constant 0 : i32
    %c63_i32 = arith.constant 63 : i32
    %c1_i32 = arith.constant 1 : i32
    %c64_i32 = arith.constant 64 : i32
    %c0 = arith.constant 0 : index
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %pt = openfhe.decrypt %cc, %extracted, %sk : (!cc, !ct, !sk) -> !pt
    %0 = openfhe.decode_ckks %pt : !pt -> tensor<1x64xf32>
    %1 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xf32>)  : i32 {
      %2 = arith.subi %c63_i32, %arg1 : i32
      %3 = arith.index_cast %2 : i32 to index
      %extracted_0 = tensor.extract %0[%c0, %3] : tensor<1x64xf32>
      %inserted = tensor.insert %extracted_0 into %arg2[%c0, %3] : tensor<1x64xf32>
      scf.yield %inserted : tensor<1x64xf32>
    }
    return %1 : tensor<1x64xf32>
  }
  func.func @matvec_roll__generate_crypto_context() -> !cc {
    %params = openfhe.gen_params  <mulDepth = 1, plainMod = 0, firstModSize = 55, scalingModSize = 45> : () -> !params
    %cc = openfhe.gen_context %params <supportFHE = false> : (!params) -> !cc
    return %cc : !cc
  }
  func.func @matvec_roll__configure_crypto_context(%cc: !cc, %sk: !sk) -> !cc {
    openfhe.gen_rotkey %cc, %sk <indices = [7, 40, 2, 16, 4, 56, 6, 32, 1, 8, 3, 48, 24, 5]> : (!cc, !sk) -> ()
    return %cc : !cc
  }
}

