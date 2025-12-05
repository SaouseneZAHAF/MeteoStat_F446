/**
  ******************************************************************************
  * @file    model_ia_data_params.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2025-12-05T11:35:39+0100
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

#include "model_ia_data_params.h"


/**  Activations Section  ****************************************************/
ai_handle g_model_ia_activations_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(NULL),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};




/**  Weights Section  ********************************************************/
AI_ALIGNED(32)
const ai_u64 s_model_ia_weights_array_u64[119] = {
  0x19bebc8133cb96fbU, 0xbf355581edaac7d4U, 0xe27522197fea3548U, 0x9c81f8ebdb81c3c7U,
  0x8122270aece3b578U, 0x78a34722e4de7b14U, 0x8f81f8df02f0fa81U, 0x4781737c55602ee7U,
  0x24df1ee67f4e83ffU, 0x5203257f0221e9e7U, 0xfc75e45bf87f583bU, 0x72fca481e26f81abU,
  0xcdb0d27ffaf78267U, 0x824f9cef7f33f176U, 0xf88dae7f67f78bf6U, 0x81aaee898136b1b9U,
  0x1448ff06921ad3beU, 0x81d8d8247f8b3502U, 0x156d057f15eb5af7U, 0xca5377f56489baeU,
  0x2bde81c084cddb88U, 0xf213bc81d515a525U, 0x7f3741797fb8fe43U, 0x57dfbea9f2aadc7fU,
  0x531228a9813d0e6cU, 0x164abaaa927be281U, 0x78e77fe824f97ffeU, 0x1c744e6c81333849U,
  0xfffffc0900000000U, 0x61600000402U, 0xfffff5cf00000000U, 0xfffff8edU,
  0x350000030eU, 0xfffff3a4000002d8U, 0xfffff2b10000004fU, 0x1962000000abU,
  0xfffffa60U, 0x34f00000000U, 0xfffffac800001169U, 0xfffff5e1U,
  0x55f00000000U, 0xfffff61ffffffa91U, 0xfffff7cd000006b7U, 0xfffffd91000000cdU,
  0x3da31d997f990efdU, 0x8591eb23da8dd3eU, 0x4b3bb215fe8addcU, 0x1eb9e52ab26aa7f4U,
  0xeb3e45fcf1d37296U, 0x677e092bf45ce7e4U, 0x610e40097f12c01cU, 0x32edc626b1c9a2a2U,
  0x385573e7f37f36e8U, 0xc71616f76543fcbeU, 0xf4ac751862f13a4eU, 0x5a191d1f17452b14U,
  0x34ed81d354e03f35U, 0x6ae00aabe6c82727U, 0xb9b5ffe5f8d042d2U, 0xa272e18373f2539U,
  0xe0bdbf76ac81e7f9U, 0x551be25abf2044baU, 0xf31c6c33e1e35f0bU, 0xbcf089c6872234beU,
  0x9024db98ad5ea9e7U, 0xa5353b29f08161e0U, 0xbeda6bb3663dc1f4U, 0xce948cf5b33a973cU,
  0xc8d4d5bb81ded2ffU, 0x365fd8b4c2cfce56U, 0x235e135472ee96daU, 0xf051eced19ba4047U,
  0x291fc154c6958f8eU, 0x8b4f1ab85bd5e4d7U, 0x59f95a5b8173c376U, 0x6800f2ff5a61b6f4U,
  0xb6402ba2db4a2848U, 0xe2b753244143219cU, 0xf44236d642e4d97bU, 0x5c61237f9fe71da7U,
  0x58542f9bb3c1b83bU, 0x6681c7a84bb72337U, 0xec482efdeb42a4c5U, 0x4b38f62b6e68daf8U,
  0xa7b7bc52f526c83fU, 0xb57f15e5f6b9ee27U, 0xbfd1a5cf45b8faf6U, 0x4b2bd731200b3ae9U,
  0xb93e312a7ffae430U, 0x2b60c7f9a1366560U, 0xd1eec4852eed6aa8U, 0x4b99b1cbf261c8cbU,
  0x9a9197df246f4198U, 0xa0c015df94fd7f48U, 0xbae720b2cfccf61dU, 0xdb892d5a63a7fcc2U,
  0xdebe2e8a8102de9aU, 0x5ac0fe026ddb757dU, 0xc6e9f86d6f2688caU, 0x67763c72225d4f93U,
  0x4610b5c60b0f6f66U, 0x7f57d001ad54ddf1U, 0x6104d317f332ffa8U, 0x31a852c0acc025e5U,
  0x83a44bf87f2a3371U, 0x48497df56d813219U, 0xd929f43d1e2c9452U, 0x9f35c5d831f3e75cU,
  0xb93fffffdb9U, 0xb670000030dU, 0xfffff830fffff981U, 0xfffff92c000002ffU,
  0xfffffc490000031aU, 0x75e00000310U, 0x40d00000000U, 0xfffffa2a0000204aU,
  0x822f4cf7871b2d81U, 0xd86b7d92f5618a1eU, 0x1d7U,
};


ai_handle g_model_ia_weights_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(s_model_ia_weights_array_u64),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};

