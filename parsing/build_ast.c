/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 12:55:52 by yuawang           #+#    #+#             */
/*   Updated: 2025/07/28 21:44:38 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// norminette reason, using t_idx where idx.i is beg_idx and idx.j is end_idx
int	build_right(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx)
{
	int	i;
	int	count;
	int	search_result;

	i = idx.j;
	while (i >= idx.i)
	{
		if (arg[i].prio == priority && is_rdrct(arg[i].type))
		{
			prompt->type = (t_operator)arg[i].type;
			prompt->arg = gc_malloc(2 * sizeof(char *), AST);
			prompt->arg[0] = ft_strdup(arg[i + 1].content, AST);
			prompt->arg[1] = NULL;
			prompt->right = NULL;
			idx.j = i;
			prompt->left = gc_malloc(sizeof(t_sh_prompt), AST);
			search_result = build_ast(arg, prompt->left, priority + 1, idx);
			if (search_result == ERROR_CASE)
				return (ERROR_CASE);
			else if (search_result == NOT_FOUND)
			{
				gc_free(prompt->left);
				prompt->left = NULL;
			}
			return (FOUND);
		}
		i--;
	}
	i = idx.i;
	count = 0;
	while (arg[i].content != NULL)
	{
		if (arg[i].prio == -1)
			count++;
		if (arg[i].type == PIPE_TOKEN)
			break ;
		i++;
	}
	if (!count)
		return (NOT_FOUND);
	prompt->type = COMMAND;
	prompt->arg = gc_malloc((count + 1) * sizeof(char *), AST);
	i = 0;
	while (i < count)
	{
		if (arg[idx.i].prio == -1)
		{
			prompt->arg[i] = ft_strdup(arg[idx.i].content, AST);
			i++;
		}
		idx.i++;
	}
	prompt->arg[count] = NULL;
	prompt->left = NULL;
	prompt->right = NULL;
	return (FOUND);
}

// norminette reason, using t_idx where idx.i is beg_idx and idx.j is end_idx
int	build_ast(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx)
{
	int	i;
	int	count;
	int	tmp;
	int	search_result;

	i = idx.j - 1;
	while (i >= idx.i)
	{
		if (arg[i].prio == priority)
		{
			prompt->type = (t_operator)arg[i].type;
			if (prompt->type == PIPE)
				prompt->arg = NULL;
			else if (is_rdrct(arg[i].type))
			{
				prompt->arg = gc_malloc(2 * sizeof(char *), AST);
				prompt->arg[0] = ft_strdup(arg[i + 1].content, AST);
				prompt->arg[1] = NULL;
				prompt->right = NULL;
			}
			else
			{
				i--;
				continue ;
			}
			tmp = idx.j;
			idx.j = i;
			prompt->left = gc_malloc(sizeof(t_sh_prompt), AST);
			search_result = build_ast(arg, prompt->left, priority + 1, idx);
			if (search_result == ERROR_CASE)
				return (ERROR_CASE);
			else if (search_result == NOT_FOUND)
			{
				gc_free(prompt->left);
				prompt->left = NULL;
			}
// only pipe has right build
			if (prompt->type == PIPE)
			{
				idx.i = i + 1;
				if (idx.i == tmp)
					return (syntax_error(arg[tmp].content), ERROR_CASE);
				idx.j = tmp;
				prompt->right = gc_malloc(sizeof(t_sh_prompt), AST);
				search_result = build_right(arg, prompt->right, priority + 1, idx);
				if (search_result == ERROR_CASE)
					return (ERROR_CASE);
				else if (search_result == NOT_FOUND)
				{
					gc_free(prompt->right);
					prompt->right = NULL;
				}
			}
			return (FOUND);
		}
		i--;
	}
	i = idx.i;
	count = 0;
	while (arg[i].content != NULL)
	{
		if (arg[i].prio == -1)
			count++;
		if (arg[i].type == PIPE_TOKEN)
			break ;
		i++;
	}
	if (!count)
		return (NOT_FOUND);
	prompt->type = COMMAND;
	prompt->arg = gc_malloc((count + 1) * sizeof(char *), AST);
	i = 0;
	while (i < count)
	{
		if (arg[idx.i].prio == -1)
		{
			prompt->arg[i] = ft_strdup(arg[idx.i].content, AST);
			i++;
		}
		idx.i++;
	}
	prompt->arg[count] = NULL;
	prompt->left = NULL;
	prompt->right = NULL;
	return (FOUND);
}

// // Helper function to print indentation
// void	print_indent(int depth)
// {
// 	int	i;

// 	i = 0;
// 	while (i < depth)
// 	{
// 		printf("  ");
// 		i++;
// 	}
// }

// // Helper function to print the AST structure with full details
// void	print_ast(t_sh_prompt *node, int depth)
// {
// 	int	i;

// 	if (!node)
// 	{
// 		print_indent(depth);
// 		printf("NULL\n");
// 		return ;
// 	}
	
// 	print_indent(depth);
// 	printf("NODE [depth=%d]:\n", depth);
	
// 	print_indent(depth);
// 	printf("├─ Type: ");
// 	if (node->type == COMMAND)
// 		printf("COMMAND\n");
// 	else if (node->type == PIPE)
// 		printf("PIPE\n");
// 	else if (node->type == INPUT_REDIR)
// 		printf("INPUT_REDIR (<)\n");
// 	else if (node->type == OUTPUT_REDIR)
// 		printf("OUTPUT_REDIR (>)\n");
// 	else if (node->type == APPEND_REDIR)
// 		printf("APPEND_REDIR (>>)\n");
// 	else if (node->type == HERE_DOC)
// 		printf("HERE_DOC (<<)\n");
// 	else
// 		printf("UNKNOWN (%d)\n", node->type);
	
// 	print_indent(depth);
// 	printf("├─ Args: ");
// 	if (node->arg)
// 	{
// 		printf("[");
// 		i = 0;
// 		while (node->arg[i])
// 		{
// 			printf("\"%s\"", node->arg[i]);
// 			if (node->arg[i + 1])
// 				printf(", ");
// 			i++;
// 		}
// 		printf("]\n");
// 	}
// 	else
// 		printf("NULL\n");
	
// 	print_indent(depth);
// 	printf("├─ Left child:\n");
// 	if (node->left)
// 		print_ast(node->left, depth + 1);
// 	else
// 	{
// 		print_indent(depth + 1);
// 		printf("NULL\n");
// 	}
	
// 	print_indent(depth);
// 	printf("└─ Right child:\n");
// 	if (node->right)
// 		print_ast(node->right, depth + 1);
// 	else
// 	{
// 		print_indent(depth + 1);
// 		printf("NULL\n");
// 	}
// }

// // Test function with predefined inputs
// void	test_with_input(char *test_input, char *description)
// {
// 	char		*input;
// 	t_list		*result;
// 	t_token		*token;
// 	t_sh_prompt	*prompt;
// 	t_idx		idx;
// 	int			build_result;
// 	int			i;

// 	printf("\n%s\n", "=====================================");
// 	printf("TEST: %s\n", description);
// 	printf("INPUT: \"%s\"\n", test_input);
// 	printf("%s\n", "=====================================");
	
// 	input = ft_strdup(test_input, PARSING);
// 	result = split_input(&input);
// 	if (!result)
// 	{
// 		printf("❌ Error: Failed to split input\n");
// 		return ;
// 	}
	
// 	token = token_argument(&result);
// 	if (!token)
// 	{
// 		printf("❌ Error: Failed to tokenize input\n");
// 		return ;
// 	}
	
// 	// First, order the tree to set priorities
// 	if (!order_the_tree(token, count_in_main(token), 0))
// 	{
// 		printf("❌ Error: Failed to order tree\n");
// 		return ;
// 	}

// 	// Print tokens with their priorities for debugging
// 	printf("\n📋 TOKENS AFTER PRIORITY ASSIGNMENT:\n");
// 	i = 0;
// 	while (token[i].content != NULL)
// 	{
// 		printf("  [%d] Type=", i);
// 		if (token[i].type == WORD)
// 			printf("WORD");
// 		else if (token[i].type == PIPE_TOKEN)
// 			printf("PIPE");
// 		else if (token[i].type == REDIRECT_IN)
// 			printf("REDIR_IN");
// 		else if (token[i].type == REDIRECT_OUT)
// 			printf("REDIR_OUT");
// 		else if (token[i].type == APPEND)
// 			printf("APPEND");
// 		else if (token[i].type == HERE_DOC_TOKEN)
// 			printf("HERE_DOC");
// 		else
// 			printf("UNKNOWN(%d)", token[i].type);
		
// 		printf(", Prio=%d, Content=\"%s\"\n", token[i].prio, token[i].content);
// 		i++;
// 	}
	
// 	// Build AST
// 	printf("\n🏗️  BUILDING AST...\n");
// 	prompt = gc_malloc(sizeof(t_sh_prompt), AST);
// 	idx.i = 0;
// 	idx.j = count_in_main(token);
	
// 	printf("Building with range [%d, %d)\n", idx.i, idx.j);
// 	printf("🔍 DEBUG: About to call build_ast with priority 0\n");
// 	fflush(stdout);  // Force output before potential crash
	
// 	build_result = build_ast(token, prompt, 0, idx);

// 	gc_free_context(TOKEN);
// 	printf("\n🎯 BUILD RESULT: ");
// 	if (build_result == FOUND)
// 		printf("✅ FOUND - AST built successfully\n");
// 	else if (build_result == NOT_FOUND)
// 		printf("⚠️  NOT_FOUND - No valid structure found\n");
// 	else if (build_result == ERROR_CASE)
// 		printf("❌ ERROR_CASE - Syntax error occurred\n");
// 	else
// 		printf("❓ UNKNOWN (%d)\n", build_result);
	
// 	if (build_result == FOUND)
// 	{
// 		printf("\n🌳 COMPLETE AST STRUCTURE:\n");
// 		print_ast(prompt, 0);
// 	}
	
// 	printf("\n%s\n", "=====================================");
// }

// int	main(void)
// {
// 	printf("🧪 MINISHELL AST BUILDER TEST SUITE\n");
// 	printf("===================================\n");
	
// 	// Test cases covering different scenarios
// 	test_with_input("ls", "Single command");
// 	test_with_input("ls -la", "Command with arguments");
// 	test_with_input("ls | grep txt", "Simple pipe");
// 	test_with_input("cat file.txt > output.txt", "Output redirection");
// 	test_with_input("cat < input.txt", "Input redirection");
// 	test_with_input("echo hello >> log.txt", "Append redirection");
// 	test_with_input("cat << EOF", "Here document");
// 	test_with_input("ls -la | grep txt > result.txt", "Pipe with output redirection");
// 	test_with_input("cat < input.txt | sort | uniq > output.txt", "Complex pipeline");
// 	test_with_input("echo hello | cat > file.txt", "Pipe with redirection");
// 	test_with_input("ls | wc -l | cat", "Triple pipe");
// 	test_with_input("cat file1 file2 > output", "Multiple file arguments");
	
// 	// Edge cases
// 	test_with_input("", "Empty input");
// 	test_with_input("|", "Invalid: pipe only");
// 	test_with_input("ls |", "Invalid: pipe at end");
// 	test_with_input("| ls", "Invalid: pipe at start");
// 	test_with_input("ls >", "Invalid: redirection without file");
// 	test_with_input("> output", "Invalid: redirection without command");
	
// 	// Interactive mode
// 	printf("\n🎮 INTERACTIVE MODE\n");
// 	printf("==================\n");
// 	printf("Enter commands to test (type 'exit' to quit):\n");
	
// 	char *input;
// 	while (1)
// 	{
// 		input = take_user_input("minishell_test> ");
// 		if (!input || ft_strncmp(input, "exit", 4) == 0)
// 			break;
			
// 		test_with_input(input, "Interactive input");
// 	}
	
// 	printf("\n🧹 CLEANING UP...\n");
// 	gc_free_all();
// 	printf("✅ TEST SUITE COMPLETE!\n");
// 	return (0);
// }
