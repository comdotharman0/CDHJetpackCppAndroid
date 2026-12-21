package com.cdh.jetpackcpp

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.Button
import androidx.compose.material3.Card
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.OutlinedTextField
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp

object NativeBridge {
    init {
        System.loadLibrary("native-lib")
    }

    external fun execute(opId: Int, inputs: DoubleArray): String
}

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent {
            MaterialTheme {
                MathScreen()
            }
        }
    }
}

@Composable
private fun MathScreen() {
    var inputText by remember { mutableStateOf("1, 2, 3, 4") }
    var selectedOperation by remember { mutableIntStateOf(1) }
    var splitDotProduct by remember { mutableStateOf(true) }
    var result by remember { mutableStateOf("Choose an operation and run the C++ engine.") }

    Column(
        modifier = Modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(24.dp),
        verticalArrangement = Arrangement.Center,
    ) {
        Text("C++ Math Engine", style = MaterialTheme.typography.headlineSmall)
        Spacer(Modifier.height(8.dp))
        Text(
            "Enter comma-separated numbers to evaluate with the native C++20 library.",
            style = MaterialTheme.typography.bodyMedium,
        )
        Spacer(Modifier.height(20.dp))

        OutlinedTextField(
            value = inputText,
            onValueChange = { inputText = it },
            modifier = Modifier.fillMaxWidth(),
            label = { Text("Numbers") },
            supportingText = { Text("Example: 1, 2, 3, 4") },
            singleLine = true,
        )
        Spacer(Modifier.height(16.dp))

        Text("Operation", style = MaterialTheme.typography.titleMedium)
        Spacer(Modifier.height(8.dp))
        Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
            OperationButton(
                label = "Dot Product (self / split)",
                selected = selectedOperation == 1,
                onClick = { selectedOperation = 1 },
            )
            if (selectedOperation == 1) {
                Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                    if (splitDotProduct) {
                        OutlinedButton(onClick = { splitDotProduct = false }) {
                            Text("Mode: Split")
                        }
                    } else {
                        OutlinedButton(onClick = { splitDotProduct = true }) {
                            Text("Mode: Self")
                        }
                    }
                    Text(
                        if (splitDotProduct) "First half · second half" else "Values · themselves",
                        modifier = Modifier.padding(top = 12.dp),
                        style = MaterialTheme.typography.bodyMedium,
                    )
                }
            }
            OperationButton(
                label = "L2 Norm",
                selected = selectedOperation == 2,
                onClick = { selectedOperation = 2 },
            )
            OperationButton(
                label = "Mean",
                selected = selectedOperation == 3,
                onClick = { selectedOperation = 3 },
            )
        }
        Spacer(Modifier.height(20.dp))

        Button(
            onClick = {
                val parsed = inputText.split(",").map { token ->
                    token.trim().toDoubleOrNull()?.takeIf { it.isFinite() }
                }
                if (parsed.any { it == null }) {
                    result = "Error: enter only finite numbers separated by commas."
                } else if (parsed.isEmpty()) {
                    result = "Error: enter at least one number."
                } else {
                    val operationId = when (selectedOperation) {
                        1 -> if (splitDotProduct) 1 else 0
                        2 -> 2
                        else -> 3
                    }
                    result = NativeBridge.execute(
                        operationId,
                        parsed.filterNotNull().toDoubleArray(),
                    )
                }
            },
            modifier = Modifier.fillMaxWidth(),
        ) {
            Text("Run C++ Engine")
        }
        Spacer(Modifier.height(16.dp))

        Card(modifier = Modifier.fillMaxWidth()) {
            Column(modifier = Modifier.padding(16.dp)) {
                Text("Result", style = MaterialTheme.typography.titleMedium)
                Spacer(Modifier.height(4.dp))
                Text(result, style = MaterialTheme.typography.bodyLarge)
            }
        }
    }
}

@Composable
private fun OperationButton(
    label: String,
    selected: Boolean,
    onClick: () -> Unit,
) {
    if (selected) {
        Button(onClick = onClick, modifier = Modifier.fillMaxWidth()) {
            Text(label)
        }
    } else {
        OutlinedButton(onClick = onClick, modifier = Modifier.fillMaxWidth()) {
            Text(label)
        }
    }
}
