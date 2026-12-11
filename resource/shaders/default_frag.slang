struct FragmentInput {
  float3 col : COLOR0;
};

float4 main(FragmentInput input) : SV_Target0 {
  return float4(input.col, 1.0);
}
