#include <gtest/gtest.h>


#include <cmath>
#include <complex>
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <memory>
#include <tuple>
#include <utility>
#include <vector>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "openfhe.h"  // from @openfhe

#include "generic_benchmark.h"
#include "load_rotom_bin.h"

using namespace lbcrypto;
using CiphertextT = Ciphertext<DCRTPoly>;
using ConstCiphertextT = ConstCiphertext<DCRTPoly>;
using CCParamsT = CCParams<CryptoContextCKKSRNS>;
using CryptoContextT = CryptoContext<DCRTPoly>;
using EvalKeyT = EvalKey<DCRTPoly>;
using PlaintextT = Plaintext;
using PrivateKeyT = PrivateKey<DCRTPoly>;
using PublicKeyT = PublicKey<DCRTPoly>;


std::vector<CiphertextT> matvec(CryptoContextT cc, std::vector<float> v0, std::vector<CiphertextT> v1, const std::vector<CiphertextT>& v2);
std::vector<CiphertextT> matvec__encrypt__zeros(CryptoContextT cc, PublicKeyT pk);
std::vector<CiphertextT> matvec__encrypt__arg1(CryptoContextT cc, std::vector<float> v0, PublicKeyT pk);
std::vector<float> matvec__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk);
CryptoContextT matvec__generate_crypto_context();
CryptoContextT matvec__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk);


class MatvecRollHeirProfile : public ::testing::Test {
protected:
  static inline Benchmark benchmark;
  static inline BenchmarkConfig config{1, 3};
};


TEST_F(MatvecRollHeirProfile, Configuration) {

  CryptoContextT cryptoContext;
  PublicKeyT publicKey;
  PrivateKeyT secretKey;

  benchmark.setup = {
    phase("Context Generation", [&] {
        cryptoContext = matvec__generate_crypto_context();
        auto keyPair = cryptoContext->KeyGen();
        publicKey = keyPair.publicKey;
        secretKey = keyPair.secretKey;
        cryptoContext = 
          matvec__configure_crypto_context(cryptoContext, secretKey);
    })

    // phase("Key Generation", [&] {
    //   alexnet_tiny__key_generation(...);
    // }),

    // phase("Evaluation Key Generation", [&] {
    //   alexnet_tiny__eval_key_generation(...);
    // }),

    // phase("Configuration", [&] {
    //   alexnet_tiny__configure(ctx, ui);
    // })
  };

  benchmark.run_setup({1, 3});
}


TEST_F(MatvecRollHeirProfile, Inference) {

  std::vector<float> test_input(4096);

  std::filesystem::path Path3 =
    std::filesystem::path("matvec_64/inputs/6.bin");
  std::filesystem::path Path5 =
    std::filesystem::path("matvec_64/inputs/4.bin");

  std::vector<float> pt_vector = loadBinaryInput_f(Path3, 64);
  std::vector<float> pt_matrix = loadBinaryInput_f(Path5, 4096);
  std::vector<CiphertextT> encrypted_zeros;

  std::vector<CiphertextT> encrypted_input;
  std::vector<CiphertextT> encrypted_result;
  std::vector<float> result;

  // Setup crypto context and keys
  auto cryptoContext = matvec__generate_crypto_context();
  auto keyPair = cryptoContext->KeyGen();
  auto publicKey = keyPair.publicKey;
  auto secretKey = keyPair.secretKey;
  cryptoContext = 
    matvec__configure_crypto_context(cryptoContext, secretKey);

  benchmark.inference = {
    phase("Encryption", [&] {
       encrypted_zeros = matvec__encrypt__zeros(cryptoContext, publicKey);
       encrypted_input = matvec__encrypt__arg1(cryptoContext, pt_vector, publicKey);
    }),

    phase("Encrypted Computation", [&] {
      encrypted_result = matvec(cryptoContext, pt_matrix, encrypted_input, encrypted_zeros);
    }),

    phase("Decryption", [&] {
      result = matvec__decrypt__result0(cryptoContext, encrypted_result, secretKey);
    })
  };

  benchmark.run_inference({1, 3});


  std::filesystem::path outPath =
    std::filesystem::path("matvec_64/results/result.bin");
  std::vector<float> actual_result = loadBinaryInput_f(outPath, 4096);
  // Compare the result with Rotoms testdata
  // for (size_t i = 0; i < result.size(); ++i) {
  //   EXPECT_NEAR(result[i], actual_result[i], 1e-4);
  // }
  for (size_t i = 0; i < result.size(); i+=64) {
    
      std::cout << "result[" << i << "] = " << result[i]
                << ", actual_result[" << i*64 << "] = " << actual_result[i*64] << '\n';
    
    EXPECT_NEAR(result[i], actual_result[i*64], 1e-4);
  }
  EXPECT_EQ(result.size(), actual_result.size() / 64);

}


TEST_F(MatvecRollHeirProfile, Reporting) {
  benchmark.report();
}