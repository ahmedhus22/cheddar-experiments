!cc = !openfhe.crypto_context
!ct = !openfhe.ciphertext
!params = !openfhe.cc_params
!pk = !openfhe.public_key
!pt = !openfhe.plaintext
!sk = !openfhe.private_key
#layout = #tensor_ext.layout<"{ [i0] -> [ct, slot] : ct = 0 and (-i0 + slot) mod 64 = 0 and 0 <= i0 <= 63 and 0 <= slot <= 63 }">
#original_type = #tensor_ext.original_type<originalType = tensor<64xf32>, layout = #layout>
module attributes {backend.openfhe, scheme.actual_slot_count = 4096 : i64, scheme.ckks, scheme.requested_slot_count = 64 : i64} {
  func.func private @_assign_layout_11939575172182836013(%arg0: tensor<64x64xf32>) -> tensor<64x64xf32> attributes {heir.interface = {func_name = "matvec", roles = ["client.pack"]}} {
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0.000000e+00> : tensor<64x64xf32>
    %c64_i32 = arith.constant 64 : i32
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<64x64xf32>)  : i32 {
      %1 = scf.for %arg3 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg4 = %arg2) -> (tensor<64x64xf32>)  : i32 {
        %2 = arith.subi %c0_i32, %arg1 : i32
        %3 = arith.addi %2, %arg3 : i32
        %4 = arith.addi %3, %c64_i32 : i32
        %5 = arith.floordivsi %4, %c64_i32 : i32
        %6 = arith.muli %5, %c64_i32 : i32
        %7 = arith.subi %4, %6 : i32
        %8 = arith.index_cast %arg1 : i32 to index
        %9 = arith.index_cast %arg3 : i32 to index
        %extracted = tensor.extract %arg0[%8, %9] : tensor<64x64xf32>
        %10 = arith.index_cast %7 : i32 to index
        %inserted = tensor.insert %extracted into %arg4[%10, %8] : tensor<64x64xf32>
        scf.yield %inserted : tensor<64x64xf32>
      }
      scf.yield %1 : tensor<64x64xf32>
    }
    return %0 : tensor<64x64xf32>
  }
  func.func @matvec__preprocessing(%cc: !cc, %arg0: tensor<64x64xf32>) -> memref<72x!pt> attributes {heir.interface = {entry_arg_indices = array<i64: 0>, func_name = "matvec", roles = ["server.preprocessing"]}} {
    %c-8 = arith.constant -8 : index
    %c64 = arith.constant 64 : index
    %c1 = arith.constant 1 : index
    %c8 = arith.constant 8 : index
    %c0 = arith.constant 0 : index
    %c7 = arith.constant 7 : index
    %cst = arith.constant dense<0.000000e+00> : tensor<64xf64>
    %c15 = arith.constant 15 : index
    %c22 = arith.constant 22 : index
    %alloc = memref.alloc() : memref<72x!pt>
    %0 = call @_assign_layout_11939575172182836013(%arg0) : (tensor<64x64xf32>) -> tensor<64x64xf32>
    %extracted_slice = tensor.extract_slice %0[0, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<64xf32>
    %1 = arith.extf %extracted_slice : tensor<64xf32> to tensor<64xf64>
    %pt = openfhe.make_ckks_packed_plaintext %cc, %1 : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt, %alloc[%c0] : memref<72x!pt>
    %pt_0 = openfhe.make_ckks_packed_plaintext %cc, %cst : (!cc, tensor<64xf64>) -> !pt
    memref.store %pt_0, %alloc[%c1] : memref<72x!pt>
    scf.for %arg1 = %c1 to %c8 step %c1 {
      %2 = arith.cmpi slt, %arg1, %c64 : index
      scf.if %2 {
        %extracted_slice_1 = tensor.extract_slice %0[%arg1, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<64xf32>
        %3 = arith.extf %extracted_slice_1 : tensor<64xf32> to tensor<64xf64>
        %pt_2 = openfhe.make_ckks_packed_plaintext %cc, %3 : (!cc, tensor<64xf64>) -> !pt
        %4 = arith.addi %arg1, %c1 : index
        memref.store %pt_2, %alloc[%4] : memref<72x!pt>
      }
    }
    scf.for %arg1 = %c1 to %c8 step %c1 {
      %2 = arith.muli %arg1, %c8 : index
      %3 = arith.cmpi slt, %2, %c64 : index
      scf.if %3 {
        %extracted_slice_1 = tensor.extract_slice %0[%2, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
        %4 = arith.muli %arg1, %c-8 : index
        %5 = arith.remsi %4, %c64 : index
        %6 = arith.addi %5, %c64 : index
        %7 = arith.remsi %6, %c64 : index
        %8 = arith.subi %c64, %7 : index
        %extracted_slice_2 = tensor.extract_slice %0[%2, 0] [1, %7] [1, 1] : tensor<64x64xf32> to tensor<1x?xf32>
        %extracted_slice_3 = tensor.extract_slice %0[%2, %7] [1, %8] [1, 1] : tensor<64x64xf32> to tensor<1x?xf32>
        %inserted_slice = tensor.insert_slice %extracted_slice_2 into %extracted_slice_1[0, %8] [1, %7] [1, 1] : tensor<1x?xf32> into tensor<1x64xf32>
        %inserted_slice_4 = tensor.insert_slice %extracted_slice_3 into %inserted_slice[0, 0] [1, %8] [1, 1] : tensor<1x?xf32> into tensor<1x64xf32>
        %extracted_slice_5 = tensor.extract_slice %inserted_slice_4[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
        %9 = arith.extf %extracted_slice_5 : tensor<64xf32> to tensor<64xf64>
        %pt_6 = openfhe.make_ckks_packed_plaintext %cc, %9 : (!cc, tensor<64xf64>) -> !pt
        %10 = arith.addi %arg1, %c8 : index
        memref.store %pt_6, %alloc[%10] : memref<72x!pt>
      } else {
        %4 = arith.addi %arg1, %c15 : index
        memref.store %pt_0, %alloc[%4] : memref<72x!pt>
      }
      scf.for %arg2 = %c1 to %c8 step %c1 {
        %4 = arith.addi %arg2, %2 : index
        %5 = arith.cmpi slt, %4, %c64 : index
        scf.if %5 {
          %extracted_slice_1 = tensor.extract_slice %0[%4, 0] [1, 64] [1, 1] : tensor<64x64xf32> to tensor<1x64xf32>
          %6 = arith.muli %arg1, %c-8 : index
          %7 = arith.remsi %6, %c64 : index
          %8 = arith.addi %7, %c64 : index
          %9 = arith.remsi %8, %c64 : index
          %10 = arith.subi %c64, %9 : index
          %extracted_slice_2 = tensor.extract_slice %0[%4, 0] [1, %9] [1, 1] : tensor<64x64xf32> to tensor<1x?xf32>
          %extracted_slice_3 = tensor.extract_slice %0[%4, %9] [1, %10] [1, 1] : tensor<64x64xf32> to tensor<1x?xf32>
          %inserted_slice = tensor.insert_slice %extracted_slice_2 into %extracted_slice_1[0, %10] [1, %9] [1, 1] : tensor<1x?xf32> into tensor<1x64xf32>
          %inserted_slice_4 = tensor.insert_slice %extracted_slice_3 into %inserted_slice[0, 0] [1, %10] [1, 1] : tensor<1x?xf32> into tensor<1x64xf32>
          %extracted_slice_5 = tensor.extract_slice %inserted_slice_4[0, 0] [1, 64] [1, 1] : tensor<1x64xf32> to tensor<64xf32>
          %11 = arith.extf %extracted_slice_5 : tensor<64xf32> to tensor<64xf64>
          %pt_6 = openfhe.make_ckks_packed_plaintext %cc, %11 : (!cc, tensor<64xf64>) -> !pt
          %12 = arith.addi %arg2, %c22 : index
          %13 = arith.subi %arg1, %c1 : index
          %14 = arith.muli %13, %c7 : index
          %15 = arith.addi %12, %14 : index
          memref.store %pt_6, %alloc[%15] : memref<72x!pt>
        }
      }
    }
    return %alloc : memref<72x!pt>
  }
  func.func @matvec__preprocessed(%cc: !cc, %arg0: tensor<64x64xf32>, %arg1: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg2: memref<1x!ct> {client.enc_zero_arg}, %arg3: memref<72x!pt>) -> tensor<1x!ct> attributes {heir.interface = {func_name = "matvec", roles = ["client.preprocessed", "server.evaluate"]}} {
    %c8 = arith.constant 8 : index
    %c1 = arith.constant 1 : index
    %c64 = arith.constant 64 : index
    %c7 = arith.constant 7 : index
    %c15 = arith.constant 15 : index
    %c22 = arith.constant 22 : index
    %c0 = arith.constant 0 : index
    %ct = memref.load %arg2[%c0] : memref<1x!ct>
    %0 = tensor.empty() : tensor<8x!ct>
    %inserted_slice = tensor.insert_slice %arg1 into %0[0] [1] [1] : tensor<1x!ct> into tensor<8x!ct>
    %1 = scf.for %arg4 = %c1 to %c8 step %c1 iter_args(%arg5 = %inserted_slice) -> (tensor<8x!ct>) {
      %5 = tensor.empty() : tensor<1x!ct>
      %extracted_9 = tensor.extract %arg1[%c0] : tensor<1x!ct>
      %ct_10 = openfhe.rot %cc, %extracted_9, %arg4 : (!cc, !ct, index) -> !ct
      %inserted_11 = tensor.insert %ct_10 into %5[%c0] : tensor<1x!ct>
      %inserted_slice_12 = tensor.insert_slice %inserted_11 into %arg5[%arg4] [1] [1] : tensor<1x!ct> into tensor<8x!ct>
      scf.yield %inserted_slice_12 : tensor<8x!ct>
    }
    %pt = memref.load %arg3[%c0] : memref<72x!pt>
    %extracted = tensor.extract %1[%c0] : tensor<8x!ct>
    %ct_0 = openfhe.mul_plain %cc, %extracted, %pt : (!cc, !ct, !pt) -> !ct
    %pt_1 = memref.load %arg3[%c1] : memref<72x!pt>
    %2 = tensor.empty() : tensor<1x!ct>
    %ct_2 = openfhe.add_plain_inplace %cc, %ct_0, %pt_1 : (!cc, !ct, !pt) -> !ct
    %inserted = tensor.insert %ct_2 into %2[%c0] : tensor<1x!ct>
    %3 = scf.for %arg4 = %c1 to %c8 step %c1 iter_args(%arg5 = %inserted) -> (tensor<1x!ct>) {
      %5 = arith.cmpi slt, %arg4, %c64 : index
      %6 = scf.if %5 -> (tensor<1x!ct>) {
        %7 = arith.addi %arg4, %c1 : index
        %pt_9 = memref.load %arg3[%7] : memref<72x!pt>
        %extracted_10 = tensor.extract %1[%arg4] : tensor<8x!ct>
        %ct_11 = openfhe.mul_plain %cc, %extracted_10, %pt_9 : (!cc, !ct, !pt) -> !ct
        %extracted_12 = tensor.extract %arg5[%c0] : tensor<1x!ct>
        %ct_13 = openfhe.add_inplace %cc, %extracted_12, %ct_11 : (!cc, !ct, !ct) -> !ct
        %inserted_14 = tensor.insert %ct_13 into %2[%c0] : tensor<1x!ct>
        scf.yield %inserted_14 : tensor<1x!ct>
      } else {
        scf.yield %arg5 : tensor<1x!ct>
      }
      scf.yield %6 : tensor<1x!ct>
    }
    %extracted_3 = tensor.extract %3[%c0] : tensor<1x!ct>
    %ct_4 = openfhe.add_plain_inplace %cc, %extracted_3, %pt_1 : (!cc, !ct, !pt) -> !ct
    %inserted_5 = tensor.insert %ct_4 into %2[%c0] : tensor<1x!ct>
    %4 = scf.for %arg4 = %c1 to %c8 step %c1 iter_args(%arg5 = %inserted_5) -> (tensor<1x!ct>) {
      %5 = arith.muli %arg4, %c8 : index
      %6 = arith.cmpi slt, %5, %c64 : index
      %7 = scf.if %6 -> (tensor<1x!ct>) {
        %9 = arith.addi %arg4, %c8 : index
        %pt_14 = memref.load %arg3[%9] : memref<72x!pt>
        %ct_15 = openfhe.mul_plain %cc, %extracted, %pt_14 : (!cc, !ct, !pt) -> !ct
        %ct_16 = openfhe.add_plain_inplace %cc, %ct_15, %pt_1 : (!cc, !ct, !pt) -> !ct
        %inserted_17 = tensor.insert %ct_16 into %2[%c0] : tensor<1x!ct>
        scf.yield %inserted_17 : tensor<1x!ct>
      } else {
        %9 = arith.addi %arg4, %c15 : index
        %pt_14 = memref.load %arg3[%9] : memref<72x!pt>
        %splat = tensor.splat %ct : tensor<1x!ct>
        %extracted_15 = tensor.extract %splat[%c0] : tensor<1x!ct>
        %ct_16 = openfhe.add_plain_inplace %cc, %extracted_15, %pt_14 : (!cc, !ct, !pt) -> !ct
        %inserted_17 = tensor.insert %ct_16 into %2[%c0] : tensor<1x!ct>
        scf.yield %inserted_17 : tensor<1x!ct>
      }
      %8 = scf.for %arg6 = %c1 to %c8 step %c1 iter_args(%arg7 = %7) -> (tensor<1x!ct>) {
        %9 = arith.addi %arg6, %5 : index
        %10 = arith.cmpi slt, %9, %c64 : index
        %11 = scf.if %10 -> (tensor<1x!ct>) {
          %12 = arith.addi %arg6, %c22 : index
          %13 = arith.subi %arg4, %c1 : index
          %14 = arith.muli %13, %c7 : index
          %15 = arith.addi %12, %14 : index
          %pt_14 = memref.load %arg3[%15] : memref<72x!pt>
          %extracted_15 = tensor.extract %1[%arg6] : tensor<8x!ct>
          %ct_16 = openfhe.mul_plain %cc, %extracted_15, %pt_14 : (!cc, !ct, !pt) -> !ct
          %extracted_17 = tensor.extract %arg7[%c0] : tensor<1x!ct>
          %ct_18 = openfhe.add_inplace %cc, %extracted_17, %ct_16 : (!cc, !ct, !ct) -> !ct
          %inserted_19 = tensor.insert %ct_18 into %2[%c0] : tensor<1x!ct>
          scf.yield %inserted_19 : tensor<1x!ct>
        } else {
          scf.yield %arg7 : tensor<1x!ct>
        }
        scf.yield %11 : tensor<1x!ct>
      }
      %extracted_9 = tensor.extract %8[%c0] : tensor<1x!ct>
      %ct_10 = openfhe.rot %cc, %extracted_9, %5 : (!cc, !ct, index) -> !ct
      %extracted_11 = tensor.extract %arg5[%c0] : tensor<1x!ct>
      %ct_12 = openfhe.add_inplace %cc, %extracted_11, %ct_10 : (!cc, !ct, !ct) -> !ct
      %inserted_13 = tensor.insert %ct_12 into %2[%c0] : tensor<1x!ct>
      scf.yield %inserted_13 : tensor<1x!ct>
    }
    %extracted_6 = tensor.extract %4[%c0] : tensor<1x!ct>
    %ct_7 = openfhe.mod_reduce_inplace %cc, %extracted_6 : (!cc, !ct) -> !ct
    %inserted_8 = tensor.insert %ct_7 into %2[%c0] : tensor<1x!ct>
    return %inserted_8 : tensor<1x!ct>
  }
  func.func @matvec(%cc: !cc, %arg0: tensor<64x64xf32>, %arg1: tensor<1x!ct> {heir.kernel_info = {gap_factor = 1 : i64, result_shape = array<i64: 64>}, tensor_ext.original_type = #original_type}, %arg2: memref<1x!ct> {client.enc_zero_arg}) -> (tensor<1x!ct> {tensor_ext.original_type = #original_type}) attributes {heir.interface = {func_name = "matvec", input_types = [tensor<64x64xf32>, tensor<64xf32>], result_types = [tensor<64xf32>], roles = ["entry"]}} {
    %0 = call @matvec__preprocessing(%cc, %arg0) : (!cc, tensor<64x64xf32>) -> memref<72x!pt>
    %1 = call @matvec__preprocessed(%cc, %arg0, %arg1, %arg2, %0) : (!cc, tensor<64x64xf32>, tensor<1x!ct>, memref<1x!ct>, memref<72x!pt>) -> tensor<1x!ct>
    return %1 : tensor<1x!ct>
  }
  func.func @matvec__encrypt__zeros(%cc: !cc, %pk: !pk) -> memref<1x!ct> attributes {heir.interface = {func_name = "matvec", roles = ["client.encrypt_zero"]}} {
    %c0 = arith.constant 0 : index
    %cst = arith.constant dense<0.000000e+00> : tensor<64xf64>
    %alloc = memref.alloc() : memref<1x!ct>
    %pt = openfhe.make_ckks_packed_plaintext %cc, %cst : (!cc, tensor<64xf64>) -> !pt
    %ct = openfhe.encrypt %cc, %pt, %pk : (!cc, !pt, !pk) -> !ct
    memref.store %ct, %alloc[%c0] : memref<1x!ct>
    return %alloc : memref<1x!ct>
  }
  func.func @matvec__encrypt__arg1(%cc: !cc, %arg0: tensor<64xf32>, %pk: !pk) -> tensor<1x!ct> attributes {heir.interface = {func_name = "matvec", index = 1 : i64, roles = ["client.encrypt"]}} {
    %c64_i32 = arith.constant 64 : i32
    %c1_i32 = arith.constant 1 : i32
    %c0_i32 = arith.constant 0 : i32
    %cst = arith.constant dense<0.000000e+00> : tensor<1x64xf32>
    %c0 = arith.constant 0 : index
    %0 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<1x64xf32>)  : i32 {
      %2 = arith.index_cast %arg1 : i32 to index
      %extracted = tensor.extract %arg0[%2] : tensor<64xf32>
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
  func.func @matvec__decrypt__result0(%cc: !cc, %arg0: tensor<1x!ct>, %sk: !sk) -> tensor<64xf32> attributes {heir.interface = {func_name = "matvec", index = 0 : i64, roles = ["client.decrypt"]}} {
    %cst = arith.constant dense<0.000000e+00> : tensor<64xf32>
    %c0_i32 = arith.constant 0 : i32
    %c63_i32 = arith.constant 63 : i32
    %c1_i32 = arith.constant 1 : i32
    %c64_i32 = arith.constant 64 : i32
    %c0 = arith.constant 0 : index
    %extracted = tensor.extract %arg0[%c0] : tensor<1x!ct>
    %pt = openfhe.decrypt %cc, %extracted, %sk : (!cc, !ct, !sk) -> !pt
    %0 = openfhe.decode_ckks %pt : !pt -> tensor<1x64xf32>
    %1 = scf.for %arg1 = %c0_i32 to %c64_i32 step %c1_i32 iter_args(%arg2 = %cst) -> (tensor<64xf32>)  : i32 {
      %2 = arith.subi %c63_i32, %arg1 : i32
      %3 = arith.index_cast %2 : i32 to index
      %extracted_0 = tensor.extract %0[%c0, %3] : tensor<1x64xf32>
      %inserted = tensor.insert %extracted_0 into %arg2[%3] : tensor<64xf32>
      scf.yield %inserted : tensor<64xf32>
    }
    return %1 : tensor<64xf32>
  }
  func.func @matvec__generate_crypto_context() -> !cc {
    %params = openfhe.gen_params  <mulDepth = 1, plainMod = 0, firstModSize = 55, scalingModSize = 45> : () -> !params
    %cc = openfhe.gen_context %params <supportFHE = false> : (!params) -> !cc
    return %cc : !cc
  }
  func.func @matvec__configure_crypto_context(%cc: !cc, %sk: !sk) -> !cc {
    openfhe.gen_rotkey %cc, %sk <indices = [7, 40, 2, 16, 4, 56, 6, 32, 1, 8, 3, 48, 24, 5]> : (!cc, !sk) -> ()
    return %cc : !cc
  }
}

