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


std::vector<CiphertextT> matvec_roll(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<float> v1);
std::vector<CiphertextT> matvec_roll__encrypt__arg0(CryptoContextT cc, std::vector<float> v0, PublicKeyT pk);
std::vector<float> matvec_roll__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk);
CryptoContextT matvec_roll__generate_crypto_context();
CryptoContextT matvec_roll__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk);


class MatvecRollRotomProfile : public ::testing::Test {
protected:
  static inline Benchmark benchmark;
  static inline BenchmarkConfig config{1, 3};
};


TEST_F(MatvecRollRotomProfile, Configuration) {

  CryptoContextT cryptoContext;
  PublicKeyT publicKey;
  PrivateKeyT secretKey;

  benchmark.setup = {
    phase("Context Generation", [&] {
        cryptoContext = matvec_roll__generate_crypto_context();
        auto keyPair = cryptoContext->KeyGen();
        publicKey = keyPair.publicKey;
        secretKey = keyPair.secretKey;
        cryptoContext = 
          matvec_roll__configure_crypto_context(cryptoContext, secretKey);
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


TEST_F(MatvecRollRotomProfile, Inference) {

  std::vector<float> test_input(4096);

  std::filesystem::path Path3 =
    std::filesystem::path("matvec_roll/inputs/3.bin");
  std::filesystem::path Path5 =
    std::filesystem::path("matvec_roll/inputs/5.bin");

  std::vector<float> in_3 = loadBinaryInput_f(Path3, 64);
  std::vector<float> in_5 = loadBinaryInput_f(Path5, 4096);

  std::vector<CiphertextT> encrypted_input;
  std::vector<CiphertextT> encrypted_result;
  std::vector<float> result;

  // Setup crypto context and keys
  auto cryptoContext = matvec_roll__generate_crypto_context();
  auto keyPair = cryptoContext->KeyGen();
  auto publicKey = keyPair.publicKey;
  auto secretKey = keyPair.secretKey;
  cryptoContext = 
    matvec_roll__configure_crypto_context(cryptoContext, secretKey);

  benchmark.inference = {
    phase("Encryption", [&] {
       encrypted_input = matvec_roll__encrypt__arg0(cryptoContext, in_3, publicKey);
    }),

    phase("Encrypted Computation", [&] {
      encrypted_result = matvec_roll(cryptoContext, encrypted_input, in_5);
    }),

    phase("Decryption", [&] {
      result = matvec_roll__decrypt__result0(cryptoContext, encrypted_result, secretKey);
    })
  };

  benchmark.run_inference({1, 3});


  std::filesystem::path outPath =
    std::filesystem::path("matvec_roll/results/result.bin");
  std::vector<float> actual_result = loadBinaryInput_f(outPath, 64);
  // Compare the result with Rotoms testdata
  for (size_t i = 0; i < result.size(); ++i) {
    // if ((i%64 == 0)) {  // Print every 64th value for debugging, Layout: [0:64:1][G:64]
    //   std::cout << "result[" << i << "] = " << result[i]
    //             << ", actual_result[" << i << "] = " << actual_result[i] << '\n';
    // }
    EXPECT_NEAR(result[i], actual_result[i], 1e-4);
  }
  EXPECT_EQ(result.size(), actual_result.size());

}


TEST_F(MatvecRollRotomProfile, Reporting) {
  benchmark.report();
}